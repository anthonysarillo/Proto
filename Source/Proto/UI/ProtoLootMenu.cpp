// Sarillo Creative Co.

#include "UI/ProtoLootMenu.h"

#include "Characters/ProtoCharacter.h"
#include "Characters/Components/ProtoBehaviorComponent.h"
#include "Characters/NonPlayer/Core/ProtoNonPlayerController.h"
#include "Characters/Player/Components/ProtoTalentComponent.h"
#include "Characters/Player/Core/ProtoPlayerController.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Components/Button.h"
#include "Components/ScrollBox.h"
#include "Components/ScrollBoxSlot.h"
#include "Components/TextBlock.h"
#include "Contact/ProtoContactableComponent.h"
#include "Data/Crime/ProtoCrimeData.h"
#include "Data/Events/ProtoEventData.h"
#include "Data/Items/ProtoItemData.h"
#include "Data/World/ProtoEnemyData.h"
#include "Data/World/ProtoTribeData.h"
#include "FunctionLibraries/ProtoCrimeFunctionLibrary.h"
#include "World/Access/ProtoAccessComponent.h"
#include "UI/Popups/ProtoQuantityPopup.h"

namespace
{
FGameplayTag ResolveCorpseLootOwnerTribe(const UProtoEnemyData* EnemyData)
{
	if (!IsValid(EnemyData))
	{
		return FGameplayTag();
	}

	if (EnemyData->TribeTag.IsValid())
	{
		return EnemyData->TribeTag;
	}

	if (IsValid(EnemyData->TribeData.Get()) && EnemyData->TribeData->TribeTag.IsValid())
	{
		return EnemyData->TribeData->TribeTag;
	}

	if (IsValid(EnemyData->CrimeData))
	{
		if (EnemyData->CrimeData->OwnerTribe.IsValid())
		{
			return EnemyData->CrimeData->OwnerTribe;
		}

		if (IsValid(EnemyData->CrimeData->OwnerTribeData.Get()))
		{
			return EnemyData->CrimeData->OwnerTribeData->TribeTag;
		}
	}

	return FGameplayTag();
}

UProtoEventData* ResolveWitnessedCorpseLootEvent(const UProtoEnemyData* EnemyData)
{
	if (!IsValid(EnemyData))
	{
		return nullptr;
	}

	if (IsValid(EnemyData->WitnessedCorpseLootEvent.Get()))
	{
		return EnemyData->WitnessedCorpseLootEvent.Get();
	}

	return IsValid(EnemyData->CrimeData) ? EnemyData->CrimeData->WitnessedTheftEvent.Get() : nullptr;
}

UProtoEventData* ResolveUnwitnessedCorpseLootEvent(const UProtoEnemyData* EnemyData)
{
	if (!IsValid(EnemyData))
	{
		return nullptr;
	}

	if (IsValid(EnemyData->UnwitnessedCorpseLootEvent.Get()))
	{
		return EnemyData->UnwitnessedCorpseLootEvent.Get();
	}

	return IsValid(EnemyData->CrimeData) ? EnemyData->CrimeData->UnwitnessedTheftEvent.Get() : nullptr;
}
}

void UProtoLootEntryWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(EntryButton))
	{
		EntryButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleEntryButtonClicked);
	}
}

void UProtoLootEntryWidget::SetLootEntry(const FProtoLootEntry& NewLootEntry)
{
	LootEntry = NewLootEntry;

	if (IsValid(EntryNameText))
	{
		if (LootEntry.EntryType == EProtoLootEntryType::Currency)
		{
			EntryNameText->SetText(NSLOCTEXT("ProtoLootEntry", "CurrencyName", "Currency"));
		}
		else
		{
			EntryNameText->SetText(IsValid(LootEntry.InventoryEntry.ItemData)
				? LootEntry.InventoryEntry.ItemData->DisplayName
				: NSLOCTEXT("ProtoLootEntry", "MissingItemName", "Missing Item"));
		}
	}

	if (IsValid(QuantityText))
	{
		const int32 Quantity = LootEntry.EntryType == EProtoLootEntryType::Currency
			? LootEntry.CurrencyAmount
			: LootEntry.InventoryEntry.Quantity;
		QuantityText->SetText(FText::Format(
			NSLOCTEXT("ProtoLootEntry", "QuantityFormat", "x{0}"),
			FText::AsNumber(Quantity)));
	}
}

void UProtoLootEntryWidget::HandleEntryButtonClicked()
{
	OnLootEntryClicked.Broadcast(LootEntry);
}

void UProtoLootMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(TakeAllButton))
	{
		TakeAllButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleTakeAllButtonClicked);
	}

	if (IsValid(CloseButton))
	{
		CloseButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleCloseButtonClicked);
	}
}

void UProtoLootMenu::NativeDestruct()
{
	if (UProtoInventoryComponent* SourceInventory = GetLootSourceInventory())
	{
		SourceInventory->OnInventoryChanged.RemoveDynamic(this, &ThisClass::HandleLootSourceInventoryChanged);
	}

	Super::NativeDestruct();
}

void UProtoLootMenu::SetLootContext(AActor* NewLootSource, AProtoCharacter* NewLootingCharacter)
{
	if (UProtoInventoryComponent* SourceInventory = GetLootSourceInventory())
	{
		SourceInventory->OnInventoryChanged.RemoveDynamic(this, &ThisClass::HandleLootSourceInventoryChanged);
	}

	LootSource = NewLootSource;
	LootingCharacter = NewLootingCharacter;

	if (UProtoInventoryComponent* SourceInventory = GetLootSourceInventory())
	{
		SourceInventory->OnInventoryChanged.AddUniqueDynamic(this, &ThisClass::HandleLootSourceInventoryChanged);
	}

	RefreshLoot();
}

void UProtoLootMenu::RefreshLoot()
{
	UProtoInventoryComponent* SourceInventory = GetLootSourceInventory();

	if (IsValid(LootTitleText))
	{
		if (IsValid(LootSource))
		{
			if (const UProtoContactableComponent* ContactableComponent = LootSource->FindComponentByClass<UProtoContactableComponent>())
			{
				LootTitleText->SetText(ContactableComponent->GetDisplayName());
			}
			else
			{
				LootTitleText->SetText(FText::FromString(LootSource->GetName()));
			}
		}
		else
		{
			LootTitleText->SetText(NSLOCTEXT("ProtoLootMenu", "MissingLootSource", "Loot"));
		}
	}

	if (!IsValid(LootScrollBox))
	{
		return;
	}

	LootScrollBox->ClearChildren();
	if (!IsValid(SourceInventory) || !LootEntryClass)
	{
		CloseIfEmpty();
		return;
	}

	if (SourceInventory->GetCurrency() > 0)
	{
		FProtoLootEntry CurrencyLootEntry;
		CurrencyLootEntry.EntryType = EProtoLootEntryType::Currency;
		CurrencyLootEntry.CurrencyAmount = SourceInventory->GetCurrency();

		UProtoLootEntryWidget* EntryWidget = CreateWidget<UProtoLootEntryWidget>(GetOwningPlayer(), LootEntryClass);
		if (IsValid(EntryWidget))
		{
			EntryWidget->SetLootEntry(CurrencyLootEntry);
			EntryWidget->OnLootEntryClicked.AddUniqueDynamic(this, &ThisClass::HandleLootEntryClicked);

			if (UScrollBoxSlot* EntrySlot = Cast<UScrollBoxSlot>(LootScrollBox->AddChild(EntryWidget)))
			{
				EntrySlot->SetPadding(LootEntryPadding);
				EntrySlot->SetHorizontalAlignment(LootEntryHorizontalAlignment);
				EntrySlot->SetVerticalAlignment(LootEntryVerticalAlignment);
			}
		}
	}

	for (const FProtoInventoryEntry& InventoryEntry : SourceInventory->GetItems())
	{
		if (!IsValid(InventoryEntry.ItemData)
			|| !InventoryEntry.ItemData->bShowInInventoryMenu
			|| InventoryEntry.Quantity <= 0)
		{
			continue;
		}

		FProtoLootEntry ItemLootEntry;
		ItemLootEntry.EntryType = EProtoLootEntryType::Item;
		ItemLootEntry.InventoryEntry = InventoryEntry;

		UProtoLootEntryWidget* EntryWidget = CreateWidget<UProtoLootEntryWidget>(GetOwningPlayer(), LootEntryClass);
		if (!IsValid(EntryWidget))
		{
			continue;
		}

		EntryWidget->SetLootEntry(ItemLootEntry);
		EntryWidget->OnLootEntryClicked.AddUniqueDynamic(this, &ThisClass::HandleLootEntryClicked);

		if (UScrollBoxSlot* EntrySlot = Cast<UScrollBoxSlot>(LootScrollBox->AddChild(EntryWidget)))
		{
			EntrySlot->SetPadding(LootEntryPadding);
			EntrySlot->SetHorizontalAlignment(LootEntryHorizontalAlignment);
			EntrySlot->SetVerticalAlignment(LootEntryVerticalAlignment);
		}
	}

	CloseIfEmpty();
}

UProtoInventoryComponent* UProtoLootMenu::GetLootSourceInventory() const
{
	return IsValid(LootSource) ? LootSource->FindComponentByClass<UProtoInventoryComponent>() : nullptr;
}

UProtoInventoryComponent* UProtoLootMenu::GetLootingInventory() const
{
	return IsValid(LootingCharacter) ? LootingCharacter->GetInventoryComponent() : nullptr;
}

bool UProtoLootMenu::IsStealingFromLivingCharacter() const
{
	const AProtoCharacter* CharacterLootSource = Cast<AProtoCharacter>(LootSource);
	return IsValid(CharacterLootSource) && !CharacterLootSource->IsDead();
}

float UProtoLootMenu::CalculateStealSuccessChance() const
{
	const AProtoPlayerState* PlayerState = IsValid(LootingCharacter)
		? LootingCharacter->GetPlayerState<AProtoPlayerState>()
		: nullptr;
	const UProtoTalentComponent* TalentComponent = IsValid(PlayerState) ? PlayerState->GetTalentComponent() : nullptr;
	const int32 StealthValue = IsValid(TalentComponent) ? TalentComponent->GetTalentValueById(StealthTalentId) : 0;
	return FMath::Clamp(
		static_cast<float>(StealthValue) / 100.f,
		FMath::Clamp(MinimumStealSuccessChance, 0.f, 1.f),
		FMath::Clamp(MaximumStealSuccessChance, 0.f, 1.f));
}

bool UProtoLootMenu::CanTakeLootFromCurrentSource()
{
	if (!IsStealingFromLivingCharacter())
	{
		return true;
	}

	const float StealSuccessChance = CalculateStealSuccessChance();
	const bool bSucceeded = FMath::FRand() <= StealSuccessChance;
	UE_LOG(LogTemp, Log, TEXT("Steal attempt: Source=%s Looter=%s Chance=%.2f Success=%s."),
		*GetNameSafe(LootSource),
		*GetNameSafe(LootingCharacter),
		StealSuccessChance,
		bSucceeded ? TEXT("true") : TEXT("false"));

	if (!bSucceeded)
	{
		ReportLivingTheftIfNeeded();
		NotifyLivingTheftTargetCaughtPlayer();
		if (AProtoPlayerController* PlayerController = Cast<AProtoPlayerController>(GetOwningPlayer()))
		{
			PlayerController->QueueGameplayPopupMessage(NSLOCTEXT("ProtoLootMenu", "CaughtStealingMessage", "You were caught stealing."));
		}
		OnCloseRequested.Broadcast();
	}

	return bSucceeded;
}

void UProtoLootMenu::CloseIfEmpty()
{
	const UProtoInventoryComponent* SourceInventory = GetLootSourceInventory();
	if (IsValid(SourceInventory) && SourceInventory->HasLoot())
	{
		return;
	}

	DisableLootSourceContactIfEmpty();
	OnCloseRequested.Broadcast();
}

void UProtoLootMenu::DisableLootSourceContactIfEmpty() const
{
	const UProtoInventoryComponent* SourceInventory = GetLootSourceInventory();
	if (!IsValid(SourceInventory) || SourceInventory->HasLoot() || !IsValid(LootSource))
	{
		return;
	}

	if (UProtoContactableComponent* ContactableComponent = LootSource->FindComponentByClass<UProtoContactableComponent>())
	{
		ContactableComponent->SetRuntimeContactInfo(
			ContactableComponent->GetContactableType(),
			ContactableComponent->GetDisplayName(),
			FText::GetEmpty(),
			FText::GetEmpty(),
			false);
	}
}

void UProtoLootMenu::HandleTakeAllButtonClicked()
{
	UProtoInventoryComponent* SourceInventory = GetLootSourceInventory();
	UProtoInventoryComponent* TargetInventory = GetLootingInventory();
	if (!IsValid(SourceInventory) || !IsValid(TargetInventory))
	{
		return;
	}

	if (!CanTakeLootFromCurrentSource())
	{
		return;
	}

	if (SourceInventory->TransferAllTo(TargetInventory))
	{
		ReportLootTheftIfNeeded();
	}
	RefreshLoot();
}

void UProtoLootMenu::HandleCloseButtonClicked()
{
	OnCloseRequested.Broadcast();
}

void UProtoLootMenu::HandleLootEntryClicked(FProtoLootEntry LootEntry)
{
	const int32 MaximumQuantity = LootEntry.EntryType == EProtoLootEntryType::Currency
		? LootEntry.CurrencyAmount
		: LootEntry.InventoryEntry.Quantity;
	if (MaximumQuantity > 1 && QuantityPopupClass)
	{
		ShowLootQuantityPopup(LootEntry, MaximumQuantity);
		return;
	}

	TakeLootEntryQuantity(LootEntry, 1);
}

void UProtoLootMenu::ShowLootQuantityPopup(FProtoLootEntry LootEntry, int32 MaximumQuantity)
{
	if (MaximumQuantity <= 1 || !QuantityPopupClass)
	{
		TakeLootEntryQuantity(LootEntry, 1);
		return;
	}

	if (IsValid(ActiveQuantityPopup))
	{
		ActiveQuantityPopup->RemoveFromParent();
	}

	PendingLootEntry = LootEntry;
	ActiveQuantityPopup = CreateWidget<UProtoQuantityPopup>(GetOwningPlayer(), QuantityPopupClass);
	if (!IsValid(ActiveQuantityPopup))
	{
		TakeLootEntryQuantity(LootEntry, MaximumQuantity);
		return;
	}

	const FText EntryName = LootEntry.EntryType == EProtoLootEntryType::Currency
		? NSLOCTEXT("ProtoLootMenu", "CurrencyName", "Currency")
		: IsValid(LootEntry.InventoryEntry.ItemData) ? LootEntry.InventoryEntry.ItemData->DisplayName : NSLOCTEXT("ProtoLootMenu", "ItemNameFallback", "Item");

	ActiveQuantityPopup->ConfigurePopup(
		FText::Format(NSLOCTEXT("ProtoLootMenu", "TakeQuantityTitle", "Take how many {0}?"), EntryName),
		1,
		MaximumQuantity,
		MaximumQuantity);
	ActiveQuantityPopup->OnConfirmed.AddUniqueDynamic(this, &ThisClass::HandleLootQuantityConfirmed);
	ActiveQuantityPopup->OnCanceled.AddUniqueDynamic(this, &ThisClass::HandleLootQuantityCanceled);
	ActiveQuantityPopup->AddToViewport(100);
}

void UProtoLootMenu::TakeLootEntryQuantity(const FProtoLootEntry& LootEntry, int32 Quantity)
{
	UProtoInventoryComponent* SourceInventory = GetLootSourceInventory();
	UProtoInventoryComponent* TargetInventory = GetLootingInventory();
	if (!IsValid(SourceInventory) || !IsValid(TargetInventory))
	{
		return;
	}

	if (!CanTakeLootFromCurrentSource())
	{
		return;
	}

	if (LootEntry.EntryType == EProtoLootEntryType::Currency)
	{
		const int32 CurrencyToTransfer = FMath::Min(SourceInventory->GetCurrency(), FMath::Clamp(Quantity, 1, LootEntry.CurrencyAmount));
		if (CurrencyToTransfer > 0 && TargetInventory->AddCurrency(CurrencyToTransfer))
		{
			SourceInventory->RemoveCurrency(CurrencyToTransfer);
			ReportLootTheftIfNeeded();
		}
	}
	else
	{
		const int32 QuantityToTransfer = FMath::Clamp(Quantity, 1, LootEntry.InventoryEntry.Quantity);
		if (SourceInventory->TransferItemTo(TargetInventory, LootEntry.InventoryEntry, QuantityToTransfer))
		{
			ReportLootTheftIfNeeded();
		}
	}

	RefreshLoot();
}

void UProtoLootMenu::HandleLootSourceInventoryChanged()
{
	RefreshLoot();
}

void UProtoLootMenu::HandleLootQuantityConfirmed(int32 Quantity)
{
	ActiveQuantityPopup = nullptr;
	TakeLootEntryQuantity(PendingLootEntry, Quantity);
	PendingLootEntry = FProtoLootEntry();
}

void UProtoLootMenu::HandleLootQuantityCanceled()
{
	PendingLootEntry = FProtoLootEntry();
	ActiveQuantityPopup = nullptr;
}

void UProtoLootMenu::ReportLootTheftIfNeeded() const
{
	AActor* LootingActor = LootingCharacter.Get();
	if (!IsValid(LootSource) || !IsValid(LootingActor))
	{
		return;
	}

	if (const UProtoAccessComponent* AccessComponent = LootSource->FindComponentByClass<UProtoAccessComponent>())
	{
		AccessComponent->ReportTheft(LootingActor, LootSource);
		return;
	}

	const AProtoCharacter* CorpseCharacter = Cast<AProtoCharacter>(LootSource);
	if (IsValid(CorpseCharacter) && CorpseCharacter->IsDead())
	{
		ReportCorpseLootTheftIfNeeded(CorpseCharacter->GetCombatEnemyData());
	}
}

void UProtoLootMenu::ReportLivingTheftIfNeeded() const
{
	const AProtoCharacter* LivingCharacter = Cast<AProtoCharacter>(LootSource);
	if (!IsValid(LivingCharacter) || LivingCharacter->IsDead() || !IsValid(LootingCharacter))
	{
		return;
	}

	const UProtoEnemyData* EnemyData = LivingCharacter->GetCombatEnemyData();
	const UProtoCrimeData* SourceCrimeData = IsValid(EnemyData) ? EnemyData->CrimeData.Get() : nullptr;
	if (!IsValid(SourceCrimeData))
	{
		return;
	}

	UProtoCrimeFunctionLibrary::ReportCrime(
		LootSource,
		LootingCharacter,
		LootSource,
		ResolveCorpseLootOwnerTribe(EnemyData),
		SourceCrimeData->WitnessedTheftEvent.Get(),
		SourceCrimeData->UnwitnessedTheftEvent.Get(),
		SourceCrimeData->WitnessRadius,
		SourceCrimeData->bRequiresLineOfSight,
		SourceCrimeData->bAlertWitnesses,
		SourceCrimeData->TheftWitnessReaction);
}

void UProtoLootMenu::NotifyLivingTheftTargetCaughtPlayer() const
{
	AProtoCharacter* LivingCharacter = Cast<AProtoCharacter>(LootSource);
	AProtoCharacter* StealingCharacter = LootingCharacter.Get();
	if (!IsValid(LivingCharacter) || LivingCharacter->IsDead() || !IsValid(StealingCharacter))
	{
		return;
	}

	APawn* VictimPawn = Cast<APawn>(LivingCharacter);
	AProtoNonPlayerController* VictimController = IsValid(VictimPawn)
		? Cast<AProtoNonPlayerController>(VictimPawn->GetController())
		: nullptr;
	if (!IsValid(VictimController))
	{
		return;
	}

	const UProtoBehaviorComponent* VictimBehavior = LivingCharacter->GetBehaviorComponent();
	if (IsValid(VictimBehavior) && VictimBehavior->IsAggressive())
	{
		VictimController->NotifyCrimeAttackTarget(StealingCharacter);
		return;
	}

	const UProtoEnemyData* EnemyData = LivingCharacter->GetCombatEnemyData();
	const UProtoCrimeData* SourceCrimeData = IsValid(EnemyData) ? EnemyData->CrimeData.Get() : nullptr;
	const EProtoCrimeWitnessReaction TheftReaction = IsValid(SourceCrimeData)
		? SourceCrimeData->TheftWitnessReaction
		: EProtoCrimeWitnessReaction::Warn;

	switch (TheftReaction)
	{
	case EProtoCrimeWitnessReaction::Attack:
		VictimController->NotifyCrimeAttackTarget(StealingCharacter);
		break;
	case EProtoCrimeWitnessReaction::Flee:
		VictimController->NotifyCrimeFleeTarget(StealingCharacter);
		break;
	case EProtoCrimeWitnessReaction::Warn:
		VictimController->NotifyCrimeWarningTarget(StealingCharacter);
		break;
	case EProtoCrimeWitnessReaction::Ignore:
	default:
		break;
	}
}

void UProtoLootMenu::ReportCorpseLootTheftIfNeeded(const UProtoEnemyData* EnemyData) const
{
	if (!IsValid(EnemyData) || !EnemyData->bCorpseLootIsCrime || !IsValid(LootingCharacter) || !IsValid(LootSource))
	{
		return;
	}

	const UProtoCrimeData* SourceCrimeData = EnemyData->CrimeData;
	UProtoCrimeFunctionLibrary::ReportCrime(
		LootSource,
		LootingCharacter,
		LootSource,
		ResolveCorpseLootOwnerTribe(EnemyData),
		ResolveWitnessedCorpseLootEvent(EnemyData),
		ResolveUnwitnessedCorpseLootEvent(EnemyData),
		IsValid(SourceCrimeData) ? SourceCrimeData->WitnessRadius : EnemyData->CrimeWitnessRadius,
		IsValid(SourceCrimeData) ? SourceCrimeData->bRequiresLineOfSight : EnemyData->bCrimeRequiresLineOfSight,
		IsValid(SourceCrimeData) ? SourceCrimeData->bAlertWitnesses : EnemyData->bAlertWitnessesOnCrime,
		IsValid(SourceCrimeData) ? SourceCrimeData->TheftWitnessReaction : EProtoCrimeWitnessReaction::Attack);
}
