// Sarillo Creative Co.

#include "Characters/Components/ProtoInventoryComponent.h"

#include "Characters/ProtoCharacter.h"
#include "Characters/Components/ProtoEquipmentComponent.h"
#include "Characters/Player/Components/ProtoActiveEffectComponent.h"
#include "Characters/Player/Components/ProtoConditionComponent.h"
#include "Characters/Player/Components/ProtoHumanComponent.h"
#include "Characters/Player/Components/ProtoPerkComponent.h"
#include "Characters/Player/Components/ProtoTalentComponent.h"
#include "Characters/Player/Core/ProtoPlayerController.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Data/Items/ProtoCollectibleData.h"
#include "Data/Items/ProtoProvisionData.h"
#include "Data/Items/ProtoArmorData.h"
#include "Data/Items/ProtoItemData.h"
#include "Data/Items/ProtoResourceData.h"
#include "Data/Items/ProtoWeaponData.h"
#include "GAS/Attributes/ProtoAttributeSet.h"
#include "AbilitySystemComponent.h"
#include "World/Items/ProtoWorldItem.h"

UProtoInventoryComponent::UProtoInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UProtoInventoryComponent::BeginPlay()
{
	Super::BeginPlay();

	OwningCharacter = Cast<AProtoCharacter>(GetOwner());
	BroadcastInventoryChanged();
	OnCurrencyChanged.Broadcast(Currency);
}

bool UProtoInventoryComponent::AddItem(UProtoItemData* ItemData, int32 Quantity)
{
	return AddItemWithClipAmmo(ItemData, Quantity, GetDefaultClipAmmo(ItemData));
}

bool UProtoInventoryComponent::AddItemWithClipAmmo(UProtoItemData* ItemData, int32 Quantity, int32 ClipAmmo)
{
	return AddItemWithInstanceData(ItemData, Quantity, ClipAmmo, GetDefaultCondition(ItemData));
}

bool UProtoInventoryComponent::AddItemWithInstanceData(UProtoItemData* ItemData, int32 Quantity, int32 ClipAmmo, float Condition)
{
	if (!IsValid(ItemData) || Quantity <= 0)
	{
		return false;
	}

	const UProtoWeaponData* WeaponData = Cast<UProtoWeaponData>(ItemData);
	const int32 ResolvedClipAmmo = IsValid(WeaponData) && WeaponData->UsesAmmo()
		? FMath::Clamp(ClipAmmo != INDEX_NONE ? ClipAmmo : GetDefaultClipAmmo(ItemData), 0, WeaponData->Capacity)
		: INDEX_NONE;

	const float MaxCondition = GetMaxCondition(ItemData);
	const float ResolvedCondition = MaxCondition > 0.f
		? FMath::Clamp(Condition >= 0.f ? Condition : GetDefaultCondition(ItemData), 0.f, MaxCondition)
		: -1.f;

	if (CanStackItem(ItemData))
	{
		const int32 ExistingIndex = FindItemIndex(ItemData);
		if (Items.IsValidIndex(ExistingIndex))
		{
			Items[ExistingIndex].Quantity += Quantity;
		}
		else
		{
			FProtoInventoryEntry NewEntry;
			NewEntry.ItemData = ItemData;
			NewEntry.Quantity = Quantity;
			NewEntry.ClipAmmo = ResolvedClipAmmo;
			NewEntry.Condition = ResolvedCondition;
			Items.Add(NewEntry);
		}
	}
	else
	{
		for (int32 Count = 0; Count < Quantity; ++Count)
		{
			FProtoInventoryEntry NewEntry;
			NewEntry.ItemData = ItemData;
			NewEntry.Quantity = 1;
			NewEntry.ClipAmmo = ResolvedClipAmmo;
			NewEntry.Condition = ResolvedCondition;
			Items.Add(NewEntry);
		}
	}

	BroadcastInventoryChanged();

	UE_LOG(LogTemp, Log, TEXT("Inventory added %s x%d. Backpack=%.2f/%.2f."),
		*ItemData->DisplayName.ToString(),
		Quantity,
		Backpack,
		BackpackMax);

	return true;
}

bool UProtoInventoryComponent::RemoveItem(UProtoItemData* ItemData, int32 Quantity)
{
	if (!IsValid(ItemData) || Quantity <= 0)
	{
		return false;
	}

	const int32 ExistingIndex = FindItemIndex(ItemData);
	if (!Items.IsValidIndex(ExistingIndex) || Items[ExistingIndex].Quantity < Quantity || Items[ExistingIndex].bUnpackedSpec)
	{
		return false;
	}

	Items[ExistingIndex].Quantity -= Quantity;
	if (Items[ExistingIndex].Quantity <= 0)
	{
		Items.RemoveAt(ExistingIndex);
		ClearQuickSlotsForMissingItem(ItemData);
	}

	BroadcastInventoryChanged();
	return true;
}

bool UProtoInventoryComponent::HasItem(UProtoItemData* ItemData, int32 Quantity) const
{
	if (!IsValid(ItemData) || Quantity <= 0)
	{
		return false;
	}

	FProtoInventoryEntry InventoryEntry;
	return GetInventoryEntry(ItemData, InventoryEntry) && InventoryEntry.Quantity >= Quantity;
}

int32 UProtoInventoryComponent::CountItem(UProtoItemData* ItemData) const
{
	if (!IsValid(ItemData))
	{
		return 0;
	}

	int32 Count = 0;
	for (const FProtoInventoryEntry& Entry : Items)
	{
		if (Entry.ItemData == ItemData && !Entry.bUnpackedSpec && Entry.Quantity > 0)
		{
			Count += Entry.Quantity;
		}
	}

	return Count;
}

bool UProtoInventoryComponent::DropItem(UProtoItemData* ItemData, int32 Quantity)
{
	if (!IsValid(ItemData) || Quantity <= 0 || !IsValid(OwningCharacter))
	{
		return false;
	}

	const int32 ExistingIndex = FindItemIndex(ItemData);
	if (!Items.IsValidIndex(ExistingIndex) || Items[ExistingIndex].Quantity < Quantity)
	{
		return false;
	}

	return DropInventoryEntry(Items[ExistingIndex], Quantity);
}

bool UProtoInventoryComponent::DropInventoryEntry(const FProtoInventoryEntry& InventoryEntry, int32 Quantity)
{
	if (!CanDropInventoryEntry(InventoryEntry) || Quantity <= 0 || !IsValid(OwningCharacter))
	{
		return false;
	}

	const int32 ExistingIndex = FindMatchingItemIndex(InventoryEntry);
	if (!Items.IsValidIndex(ExistingIndex) || Items[ExistingIndex].Quantity < Quantity)
	{
		return false;
	}

	UProtoItemData* ItemData = Items[ExistingIndex].ItemData;
	const int32 DroppedClipAmmo = Items[ExistingIndex].ClipAmmo;
	const float DroppedCondition = Items[ExistingIndex].Condition;

	UWorld* World = GetWorld();
	if (!IsValid(World))
	{
		return false;
	}

	TSubclassOf<AProtoWorldItem> WorldItemClass = ItemData->WorldItemClass;
	if (!WorldItemClass)
	{
		WorldItemClass = AProtoWorldItem::StaticClass();
	}

	const FVector DropLocation = OwningCharacter->GetActorLocation()
		+ OwningCharacter->GetActorForwardVector() * DropDistance
		+ FVector(0.f, 0.f, DropHeightOffset);
	const FRotator DropRotation(0.f, OwningCharacter->GetActorRotation().Yaw, 0.f);

	FActorSpawnParameters SpawnParameters;
	SpawnParameters.Owner = OwningCharacter;
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	AProtoWorldItem* DroppedWorldItem = World->SpawnActor<AProtoWorldItem>(WorldItemClass, DropLocation, DropRotation, SpawnParameters);
	if (!IsValid(DroppedWorldItem))
	{
		return false;
	}

	DroppedWorldItem->ConfigureWorldItem(ItemData, Quantity, true, DroppedClipAmmo, DroppedCondition);

	const FVector DropImpulse =
		OwningCharacter->GetActorForwardVector() * DropForwardImpulse
		+ OwningCharacter->GetActorRightVector() * FMath::RandRange(-DropRandomSideImpulse, DropRandomSideImpulse)
		+ FVector::UpVector * DropUpImpulse;
	DroppedWorldItem->EnableDroppedPhysics(DropImpulse);

	Items[ExistingIndex].Quantity -= Quantity;
	if (Items[ExistingIndex].Quantity <= 0)
	{
		Items.RemoveAt(ExistingIndex);
		ClearQuickSlotsForMissingItem(ItemData);
	}

	BroadcastInventoryChanged();

	UE_LOG(LogTemp, Log, TEXT("Inventory dropped %s x%d."), *ItemData->DisplayName.ToString(), Quantity);
	UE_LOG(LogTemp, Log, TEXT("Inventory drop spawned %s at %s with impulse %s."),
		*GetNameSafe(DroppedWorldItem),
		*DropLocation.ToString(),
		*DropImpulse.ToString());
	return true;
}

bool UProtoInventoryComponent::TransferItemTo(UProtoInventoryComponent* TargetInventory, const FProtoInventoryEntry& InventoryEntry, int32 Quantity)
{
	if (!IsValid(TargetInventory) || TargetInventory == this || !CanTransferInventoryEntry(InventoryEntry) || Quantity <= 0)
	{
		return false;
	}

	int32 RemainingToTransfer = Quantity;
	bool bTransferredAny = false;

	while (RemainingToTransfer > 0)
	{
		const int32 ExistingIndex = FindMatchingItemIndex(InventoryEntry);
		if (!Items.IsValidIndex(ExistingIndex) || Items[ExistingIndex].Quantity <= 0)
		{
			break;
		}

		const int32 QuantityToTransfer = FMath::Min(RemainingToTransfer, Items[ExistingIndex].Quantity);
		if (!TargetInventory->AddItemWithInstanceData(
			Items[ExistingIndex].ItemData,
			QuantityToTransfer,
			Items[ExistingIndex].ClipAmmo,
			Items[ExistingIndex].Condition))
		{
			break;
		}

		Items[ExistingIndex].Quantity -= QuantityToTransfer;
		RemainingToTransfer -= QuantityToTransfer;
		bTransferredAny = true;

		if (Items[ExistingIndex].Quantity <= 0)
		{
			UProtoItemData* RemovedItemData = Items[ExistingIndex].ItemData;
			Items.RemoveAt(ExistingIndex);
			ClearQuickSlotsForMissingItem(RemovedItemData);
		}
	}

	if (!bTransferredAny)
	{
		return false;
	}

	BroadcastInventoryChanged();
	return RemainingToTransfer <= 0;
}

bool UProtoInventoryComponent::TransferAllTo(UProtoInventoryComponent* TargetInventory)
{
	if (!IsValid(TargetInventory) || TargetInventory == this)
	{
		return false;
	}


	bool bTransferredAnything = false;

	const TArray<FProtoInventoryEntry> ItemsToTransfer = Items;
	for (const FProtoInventoryEntry& InventoryEntry : ItemsToTransfer)
	{
		if (IsValid(InventoryEntry.ItemData)
			&& InventoryEntry.ItemData->bShowInInventoryMenu
			&& InventoryEntry.Quantity > 0)
		{
			bTransferredAnything |= TransferItemTo(TargetInventory, InventoryEntry, InventoryEntry.Quantity);
		}
	}

	if (Currency > 0 && TargetInventory->AddCurrency(Currency))
	{
		Currency = 0;
		OnCurrencyChanged.Broadcast(Currency);
		bTransferredAnything = true;
	}

	if (bTransferredAnything)
	{
		BroadcastInventoryChanged();
	}

	return bTransferredAnything;
}

void UProtoInventoryComponent::ClearItems()
{
	if (Items.IsEmpty() && QuickSlots.IsEmpty())
	{
		return;
	}

	Items.Reset();
	QuickSlots.Reset();
	BroadcastInventoryChanged();
	OnQuickSlotsChanged.Broadcast();
}

void UProtoInventoryComponent::ClearCurrency()
{
	if (Currency <= 0)
	{
		return;
	}

	Currency = 0;
	OnCurrencyChanged.Broadcast(Currency);
}

bool UProtoInventoryComponent::HasLoot() const
{
	if (Currency > 0)
	{
		return true;
	}

	for (const FProtoInventoryEntry& InventoryEntry : Items)
	{
		if (IsValid(InventoryEntry.ItemData)
			&& InventoryEntry.ItemData->bShowInInventoryMenu
			&& InventoryEntry.Quantity > 0)
		{
			return true;
		}
	}

	return false;
}

bool UProtoInventoryComponent::GetInventoryEntry(UProtoItemData* ItemData, FProtoInventoryEntry& OutInventoryEntry) const
{
	const int32 ExistingIndex = FindItemIndex(ItemData);
	if (!Items.IsValidIndex(ExistingIndex))
	{
		return false;
	}

	OutInventoryEntry = Items[ExistingIndex];
	return true;
}

bool UProtoInventoryComponent::UnpackSpec(UProtoCollectibleData* CollectibleData)
{
	if (!IsValid(CollectibleData)
		|| CollectibleData->CollectibleItemType != EProtoCollectibleItemType::Spec
		|| HasUnpackedSpec(CollectibleData))
	{
		return false;
	}

	const int32 ExistingIndex = FindItemIndex(CollectibleData);
	if (!Items.IsValidIndex(ExistingIndex) || Items[ExistingIndex].Quantity <= 0 || Items[ExistingIndex].bUnpackedSpec)
	{
		return false;
	}

	Items[ExistingIndex].Quantity -= 1;
	if (Items[ExistingIndex].Quantity <= 0)
	{
		Items.RemoveAt(ExistingIndex);
	}

	FProtoInventoryEntry UnpackedEntry;
	UnpackedEntry.ItemData = CollectibleData;
	UnpackedEntry.Quantity = 1;
	UnpackedEntry.ClipAmmo = INDEX_NONE;
	UnpackedEntry.Condition = -1.f;
	UnpackedEntry.bUnpackedSpec = true;
	Items.Add(UnpackedEntry);

	BroadcastInventoryChanged();
	return true;
}

bool UProtoInventoryComponent::HasUnpackedSpec(UProtoCollectibleData* CollectibleData) const
{
	if (!IsValid(CollectibleData) || CollectibleData->CollectibleItemType != EProtoCollectibleItemType::Spec)
	{
		return false;
	}

	for (const FProtoInventoryEntry& Entry : Items)
	{
		if (Entry.ItemData == CollectibleData && Entry.bUnpackedSpec && Entry.Quantity > 0)
		{
			return true;
		}
	}

	return false;
}

bool UProtoInventoryComponent::CanDropInventoryEntry(const FProtoInventoryEntry& InventoryEntry) const
{
	return IsValid(InventoryEntry.ItemData)
		&& InventoryEntry.ItemData->bCanDrop
		&& InventoryEntry.Quantity > 0
		&& !InventoryEntry.bUnpackedSpec;
}

bool UProtoInventoryComponent::CanTransferInventoryEntry(const FProtoInventoryEntry& InventoryEntry) const
{
	return IsValid(InventoryEntry.ItemData)
		&& InventoryEntry.ItemData->bShowInInventoryMenu
		&& InventoryEntry.Quantity > 0
		&& !InventoryEntry.bUnpackedSpec;
}

bool UProtoInventoryComponent::SetQuickSlot(int32 SlotIndex, UProtoItemData* ItemData)
{
	if (!IsValidQuickSlotIndex(SlotIndex) || !CanAssignQuickSlotItem(ItemData) || !HasItem(ItemData, 1))
	{
		return false;
	}

	FProtoInventoryQuickSlot* ExistingQuickSlot = QuickSlots.FindByPredicate([SlotIndex](const FProtoInventoryQuickSlot& QuickSlot)
	{
		return QuickSlot.SlotIndex == SlotIndex;
	});

	if (ExistingQuickSlot)
	{
		if (ExistingQuickSlot->ItemData == ItemData)
		{
			return true;
		}

		ExistingQuickSlot->ItemData = ItemData;
	}
	else
	{
		FProtoInventoryQuickSlot NewQuickSlot;
		NewQuickSlot.SlotIndex = SlotIndex;
		NewQuickSlot.ItemData = ItemData;
		QuickSlots.Add(NewQuickSlot);
	}

	OnQuickSlotsChanged.Broadcast();
	return true;
}

bool UProtoInventoryComponent::ClearQuickSlot(int32 SlotIndex)
{
	const int32 RemovedCount = QuickSlots.RemoveAll([SlotIndex](const FProtoInventoryQuickSlot& QuickSlot)
	{
		return QuickSlot.SlotIndex == SlotIndex;
	});

	if (RemovedCount <= 0)
	{
		return false;
	}

	OnQuickSlotsChanged.Broadcast();
	return true;
}

UProtoItemData* UProtoInventoryComponent::GetQuickSlotItem(int32 SlotIndex) const
{
	const FProtoInventoryQuickSlot* QuickSlot = QuickSlots.FindByPredicate([SlotIndex](const FProtoInventoryQuickSlot& CandidateQuickSlot)
	{
		return CandidateQuickSlot.SlotIndex == SlotIndex;
	});

	return QuickSlot ? QuickSlot->ItemData.Get() : nullptr;
}

TArray<FProtoInventoryQuickSlot> UProtoInventoryComponent::GetQuickSlots() const
{
	TArray<FProtoInventoryQuickSlot> ValidQuickSlots;
	for (const FProtoInventoryQuickSlot& QuickSlot : QuickSlots)
	{
		if (IsValidQuickSlotIndex(QuickSlot.SlotIndex)
			&& IsValid(QuickSlot.ItemData)
			&& HasItem(QuickSlot.ItemData, 1))
		{
			ValidQuickSlots.Add(QuickSlot);
		}
	}

	ValidQuickSlots.Sort([](const FProtoInventoryQuickSlot& Left, const FProtoInventoryQuickSlot& Right)
	{
		return Left.SlotIndex < Right.SlotIndex;
	});

	return ValidQuickSlots;
}

bool UProtoInventoryComponent::ActivateQuickSlot(int32 SlotIndex)
{
	UProtoItemData* QuickSlotItem = GetQuickSlotItem(SlotIndex);
	if (!IsValid(QuickSlotItem))
	{
		return false;
	}

	FProtoInventoryEntry InventoryEntry;
	if (!GetInventoryEntry(QuickSlotItem, InventoryEntry))
	{
		ClearQuickSlot(SlotIndex);
		return false;
	}

	UProtoEquipmentComponent* EquipmentComponent = IsValid(OwningCharacter)
		? OwningCharacter->GetEquipmentComponent()
		: nullptr;

	if (Cast<UProtoWeaponData>(QuickSlotItem))
	{
		return IsValid(EquipmentComponent) && EquipmentComponent->EquipWeaponFromInventoryEntry(InventoryEntry);
	}

	if (UProtoProvisionData* ProvisionData = Cast<UProtoProvisionData>(QuickSlotItem))
	{
		return UseProvision(ProvisionData);
	}

	return false;
}

bool UProtoInventoryComponent::UseProvision(UProtoProvisionData* ProvisionData)
{
	if (!IsValid(ProvisionData) || !IsValid(OwningCharacter))
	{
		return false;
	}

	const int32 ExistingIndex = FindItemIndex(ProvisionData);
	if (!Items.IsValidIndex(ExistingIndex) || Items[ExistingIndex].Quantity <= 0)
	{
		return false;
	}

	bool bAppliedEffect = false;
	UAbilitySystemComponent* AbilitySystemComponent = OwningCharacter->GetAbilitySystemComponent();
	const UProtoAttributeSet* AttributeSet = OwningCharacter->GetAttributeSet();
	AProtoPlayerState* ProtoPlayerState = nullptr;
	if (const APawn* OwnerPawn = Cast<APawn>(OwningCharacter))
	{
		ProtoPlayerState = OwnerPawn->GetPlayerState<AProtoPlayerState>();
	}
	const UProtoPerkComponent* PerkComponent = IsValid(ProtoPlayerState)
		? ProtoPlayerState->GetPerkComponent()
		: nullptr;

	if (IsValid(AbilitySystemComponent))
	{
		for (TSubclassOf<UGameplayEffect> GameplayEffectClass : ProvisionData->GameplayEffects)
		{
			if (!GameplayEffectClass)
			{
				continue;
			}

			const FGameplayEffectContextHandle EffectContext = AbilitySystemComponent->MakeEffectContext();
			const FGameplayEffectSpecHandle EffectSpec = AbilitySystemComponent->MakeOutgoingSpec(
				GameplayEffectClass,
				ProvisionData->GameplayEffectLevel,
				EffectContext);
			if (EffectSpec.IsValid())
			{
				if (IsValid(PerkComponent))
				{
					const float DurationMultiplier = PerkComponent->GetDrugActiveEffectDurationMultiplier(ProvisionData);
					if (!FMath::IsNearlyEqual(DurationMultiplier, 1.f))
					{
						const float Duration = EffectSpec.Data->GetDuration();
						if (Duration > 0.f)
						{
							EffectSpec.Data->SetDuration(Duration * DurationMultiplier, true);
						}
					}
				}
				AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*EffectSpec.Data.Get());
				bAppliedEffect = true;
			}
		}
	}

	if (!FMath::IsNearlyZero(ProvisionData->HealthDelta))
	{
		if (IsValid(AbilitySystemComponent) && IsValid(AttributeSet))
		{
			float HealthDelta = ProvisionData->HealthDelta;
			if (HealthDelta > 0.f && IsValid(PerkComponent))
			{
				HealthDelta *= PerkComponent->GetFirstAidHealthRestoredMultiplier(ProvisionData);
			}

			const float OldHealth = AttributeSet->GetHealth();
			const float NewHealth = FMath::Clamp(
				OldHealth + HealthDelta,
				0.f,
				AttributeSet->GetMaxHealth());
			if (!FMath::IsNearlyEqual(OldHealth, NewHealth))
			{
				AbilitySystemComponent->SetNumericAttributeBase(UProtoAttributeSet::GetHealthAttribute(), NewHealth);
				bAppliedEffect = true;
			}
		}
	}

	if (ProvisionData->MenderType == EProtoProvisionMenderType::Body)
	{
		bAppliedEffect |= OwningCharacter->UncrippleAllBodyParts();
	}

	if (ProvisionData->AllBodyPartsRestoreAmount > 0.f)
	{
		bAppliedEffect |= OwningCharacter->RestoreAllBodyPartConditions(ProvisionData->AllBodyPartsRestoreAmount);
	}

	for (const FProtoProvisionBodyPartEffect& BodyPartEffect : ProvisionData->BodyPartEffects)
	{
		if (BodyPartEffect.RestoreAmount <= 0.f)
		{
			continue;
		}

		bAppliedEffect |= OwningCharacter->RestoreBodyPartCondition(BodyPartEffect.BodyPart, BodyPartEffect.RestoreAmount);
	}

	if (IsValid(ProtoPlayerState))
	{
		if (ProvisionData->EffectDurationSeconds > 0.f)
		{
			if (UProtoActiveEffectComponent* ActiveEffectComponent = ProtoPlayerState->GetActiveEffectComponent())
			{
				bAppliedEffect |= ActiveEffectComponent->ApplyProvisionActiveEffect(ProvisionData);
			}
		}
		else if (UProtoHumanComponent* HumanComponent = ProtoPlayerState->GetHumanComponent())
		{
			for (const FProtoProvisionHumanEffect& HumanEffect : ProvisionData->HumanEffects)
			{
				if (HumanEffect.ModifierDelta == 0)
				{
					continue;
				}

				const int32 NewModifier = HumanComponent->GetModifier(HumanEffect.HumanAttribute) + HumanEffect.ModifierDelta;
				const int32 OldEffectiveValue = HumanComponent->GetEffectiveValue(HumanEffect.HumanAttribute);
				const int32 OldModifier = HumanComponent->GetModifier(HumanEffect.HumanAttribute);
				HumanComponent->SetModifier(HumanEffect.HumanAttribute, NewModifier);
				if (HumanComponent->GetModifier(HumanEffect.HumanAttribute) != OldModifier
					|| HumanComponent->GetEffectiveValue(HumanEffect.HumanAttribute) != OldEffectiveValue)
				{
					bAppliedEffect = true;
				}
			}
		}

		if (ProvisionData->EffectDurationSeconds <= 0.f)
		{
			if (UProtoTalentComponent* TalentComponent = ProtoPlayerState->GetTalentComponent())
			{
				for (const FProtoProvisionTalentEffect& TalentEffect : ProvisionData->TalentEffects)
				{
					if (TalentComponent->AddTalentValue(TalentEffect.TalentData, TalentEffect.ValueDelta))
					{
						bAppliedEffect = true;
					}
				}
			}
		}

		if (UProtoConditionComponent* ConditionComponent = ProtoPlayerState->GetConditionComponent())
		{
			if (!FMath::IsNearlyZero(ProvisionData->HungerDelta))
			{
				const float OldHunger = ConditionComponent->GetHunger();
				ConditionComponent->AddHunger(ProvisionData->HungerDelta);
				if (!FMath::IsNearlyEqual(OldHunger, ConditionComponent->GetHunger()))
				{
					bAppliedEffect = true;
				}
			}

			if (!FMath::IsNearlyZero(ProvisionData->ThirstDelta))
			{
				const float OldThirst = ConditionComponent->GetThirst();
				ConditionComponent->AddThirst(ProvisionData->ThirstDelta);
				if (!FMath::IsNearlyEqual(OldThirst, ConditionComponent->GetThirst()))
				{
					bAppliedEffect = true;
				}
			}

			if (!FMath::IsNearlyZero(ProvisionData->ExhaustionDelta))
			{
				const float OldExhaustion = ConditionComponent->GetExhaustion();
				ConditionComponent->AddExhaustion(ProvisionData->ExhaustionDelta);
				if (!FMath::IsNearlyEqual(OldExhaustion, ConditionComponent->GetExhaustion()))
				{
					bAppliedEffect = true;
				}
			}
		}
	}

	if (!bAppliedEffect)
	{
		const bool bHealthOnlyProvision =
			ProvisionData->HealthDelta > 0.f
			&& FMath::IsNearlyZero(ProvisionData->HungerDelta)
			&& FMath::IsNearlyZero(ProvisionData->ThirstDelta)
			&& FMath::IsNearlyZero(ProvisionData->ExhaustionDelta)
			&& ProvisionData->HumanEffects.IsEmpty()
			&& ProvisionData->TalentEffects.IsEmpty()
			&& FMath::IsNearlyZero(ProvisionData->AllBodyPartsRestoreAmount)
			&& ProvisionData->BodyPartEffects.IsEmpty()
			&& ProvisionData->GameplayEffects.IsEmpty();
		if (bHealthOnlyProvision && IsValid(AttributeSet) && AttributeSet->GetHealth() >= AttributeSet->GetMaxHealth())
		{
			QueueInventoryGameplayMessage(NSLOCTEXT("ProtoInventory", "AlreadyAtFullHealth", "You are already at Full Health"));
		}

		return false;
	}

	if (!RemoveItem(ProvisionData, 1))
	{
		return false;
	}

	if (IsValid(ProtoPlayerState))
	{
		if (UProtoActiveEffectComponent* ActiveEffectComponent = ProtoPlayerState->GetActiveEffectComponent())
		{
			ActiveEffectComponent->HandleProvisionConsumedForDependency(ProvisionData);
		}
	}

	UE_LOG(LogTemp, Log, TEXT("Inventory used provision %s. HealthDelta=%.2f HungerDelta=%.2f ThirstDelta=%.2f ExhaustionDelta=%.2f BodyRestore=%.2f BodyPartEffects=%d GameplayEffects=%d HumanEffects=%d TalentEffects=%d."),
		*ProvisionData->DisplayName.ToString(),
		ProvisionData->HealthDelta,
		ProvisionData->HungerDelta,
		ProvisionData->ThirstDelta,
		ProvisionData->ExhaustionDelta,
		ProvisionData->AllBodyPartsRestoreAmount,
		ProvisionData->BodyPartEffects.Num(),
		ProvisionData->GameplayEffects.Num(),
		ProvisionData->HumanEffects.Num(),
		ProvisionData->TalentEffects.Num());

	return true;
}

bool UProtoInventoryComponent::UseMenderProvisionOnItem(UProtoProvisionData* ProvisionData, UProtoItemData* TargetItemData)
{
	if (!IsValid(ProvisionData) || !IsValid(TargetItemData) || ProvisionData->MenderType == EProtoProvisionMenderType::None)
	{
		return false;
	}

	const int32 MenderIndex = FindItemIndex(ProvisionData);
	if (!Items.IsValidIndex(MenderIndex) || Items[MenderIndex].Quantity <= 0)
	{
		return false;
	}

	const bool bTargetIsWeapon = IsValid(Cast<UProtoWeaponData>(TargetItemData));
	const bool bTargetIsArmor = IsValid(Cast<UProtoArmorData>(TargetItemData));
	if ((ProvisionData->MenderType == EProtoProvisionMenderType::Weapon && !bTargetIsWeapon)
		|| (ProvisionData->MenderType == EProtoProvisionMenderType::Armor && !bTargetIsArmor))
	{
		return false;
	}

	const int32 TargetIndex = FindItemIndex(TargetItemData);
	const float MaxCondition = GetMaxCondition(TargetItemData);
	if (!Items.IsValidIndex(TargetIndex) || MaxCondition <= 0.f)
	{
		return false;
	}

	if (Items[TargetIndex].Condition >= MaxCondition)
	{
		return false;
	}

	Items[TargetIndex].Condition = MaxCondition;
	Items[MenderIndex].Quantity -= 1;
	if (Items[MenderIndex].Quantity <= 0)
	{
		UProtoItemData* RemovedMenderData = Items[MenderIndex].ItemData;
		Items.RemoveAt(MenderIndex);
		ClearQuickSlotsForMissingItem(RemovedMenderData);
	}

	BroadcastInventoryChanged();

	UE_LOG(LogTemp, Log, TEXT("Inventory used %s to mend %s to %.2f/%.2f."),
		*ProvisionData->DisplayName.ToString(),
		*TargetItemData->DisplayName.ToString(),
		MaxCondition,
		MaxCondition);

	return true;
}

bool UProtoInventoryComponent::UseSimilarItemToMend(const FProtoInventoryEntry& TargetInventoryEntry)
{
	if (!CanUseSimilarItemToMend(TargetInventoryEntry))
	{
		return false;
	}

	const int32 TargetIndex = FindMatchingItemIndex(TargetInventoryEntry);
	const int32 SourceIndex = FindSimilarMendItemIndex(TargetInventoryEntry);
	if (!Items.IsValidIndex(TargetIndex) || !Items.IsValidIndex(SourceIndex) || TargetIndex == SourceIndex)
	{
		return false;
	}

	const float MaxCondition = GetMaxCondition(TargetInventoryEntry.ItemData);
	if (MaxCondition <= 0.f || Items[TargetIndex].Condition >= MaxCondition)
	{
		return false;
	}

	UProtoItemData* SourceItemData = Items[SourceIndex].ItemData;
	const float SourceMaxCondition = GetMaxCondition(SourceItemData);
	const float SourceCondition = SourceMaxCondition > 0.f
		? FMath::Clamp(Items[SourceIndex].Condition, 0.f, SourceMaxCondition)
		: 0.f;
	const float RepairAmount = SourceMaxCondition > 0.f
		? MaxCondition * FMath::Clamp(SourceCondition / SourceMaxCondition, 0.f, 1.f)
		: 0.f;
	if (RepairAmount <= 0.f)
	{
		return false;
	}

	const float OldCondition = Items[TargetIndex].Condition;
	const float NewCondition = FMath::Clamp(Items[TargetIndex].Condition + RepairAmount, 0.f, MaxCondition);
	Items[TargetIndex].Condition = NewCondition;
	Items.RemoveAt(SourceIndex);
	ClearQuickSlotsForMissingItem(SourceItemData);
	BroadcastInventoryChanged();

	UE_LOG(LogTemp, Log, TEXT("Inventory used similar item %s to mend %s. Condition %.2f -> %.2f/%.2f SourceCondition=%.2f/%.2f RepairAmount=%.2f."),
		*GetNameSafe(SourceItemData),
		*GetNameSafe(TargetInventoryEntry.ItemData.Get()),
		OldCondition,
		NewCondition,
		MaxCondition,
		SourceCondition,
		SourceMaxCondition,
		RepairAmount);

	return true;
}

bool UProtoInventoryComponent::UseSimilarItemToMendWithSource(
	const FProtoInventoryEntry& TargetInventoryEntry,
	const FProtoInventoryEntry& SourceInventoryEntry)
{
	if (!CanUseSimilarItemToMendWithSource(TargetInventoryEntry, SourceInventoryEntry))
	{
		return false;
	}

	const int32 TargetIndex = FindMatchingItemIndex(TargetInventoryEntry);
	const int32 SourceIndex = FindMatchingItemIndex(SourceInventoryEntry);
	if (!Items.IsValidIndex(TargetIndex) || !Items.IsValidIndex(SourceIndex) || TargetIndex == SourceIndex)
	{
		return false;
	}

	const float MaxCondition = GetMaxCondition(TargetInventoryEntry.ItemData);
	if (MaxCondition <= 0.f || Items[TargetIndex].Condition >= MaxCondition)
	{
		return false;
	}

	UProtoItemData* SourceItemData = Items[SourceIndex].ItemData;
	const float SourceMaxCondition = GetMaxCondition(SourceItemData);
	const float SourceCondition = SourceMaxCondition > 0.f
		? FMath::Clamp(Items[SourceIndex].Condition, 0.f, SourceMaxCondition)
		: 0.f;
	const float RepairAmount = SourceMaxCondition > 0.f
		? MaxCondition * FMath::Clamp(SourceCondition / SourceMaxCondition, 0.f, 1.f)
		: 0.f;
	if (RepairAmount <= 0.f)
	{
		return false;
	}

	const float OldCondition = Items[TargetIndex].Condition;
	const float NewCondition = FMath::Clamp(Items[TargetIndex].Condition + RepairAmount, 0.f, MaxCondition);
	Items[TargetIndex].Condition = NewCondition;
	Items.RemoveAt(SourceIndex);
	ClearQuickSlotsForMissingItem(SourceItemData);
	BroadcastInventoryChanged();

	UE_LOG(LogTemp, Log, TEXT("Inventory used selected similar item %s to mend %s. Condition %.2f -> %.2f/%.2f SourceCondition=%.2f/%.2f RepairAmount=%.2f."),
		*GetNameSafe(SourceItemData),
		*GetNameSafe(TargetInventoryEntry.ItemData.Get()),
		OldCondition,
		NewCondition,
		MaxCondition,
		SourceCondition,
		SourceMaxCondition,
		RepairAmount);

	return true;
}

UProtoProvisionData* UProtoInventoryComponent::FindMenderProvisionForItem(UProtoItemData* TargetItemData) const
{
	if (!IsValid(TargetItemData))
	{
		return nullptr;
	}

	const bool bTargetIsWeapon = IsValid(Cast<UProtoWeaponData>(TargetItemData));
	const bool bTargetIsArmor = IsValid(Cast<UProtoArmorData>(TargetItemData));
	if (!bTargetIsWeapon && !bTargetIsArmor)
	{
		return nullptr;
	}

	for (const FProtoInventoryEntry& InventoryEntry : Items)
	{
		UProtoProvisionData* ProvisionData = Cast<UProtoProvisionData>(InventoryEntry.ItemData);
		if (!IsValid(ProvisionData) || InventoryEntry.Quantity <= 0)
		{
			continue;
		}

		if ((bTargetIsWeapon && ProvisionData->MenderType == EProtoProvisionMenderType::Weapon)
			|| (bTargetIsArmor && ProvisionData->MenderType == EProtoProvisionMenderType::Armor))
		{
			return ProvisionData;
		}
	}

	return nullptr;
}

bool UProtoInventoryComponent::CanUseSimilarItemToMend(const FProtoInventoryEntry& TargetInventoryEntry) const
{
	if (!DoesOwnerHaveSimilarItemMendingPerk()
		|| !IsValid(TargetInventoryEntry.ItemData)
		|| GetMaxCondition(TargetInventoryEntry.ItemData) <= 0.f
		|| TargetInventoryEntry.Condition < 0.f)
	{
		return false;
	}

	const float MaxCondition = GetMaxCondition(TargetInventoryEntry.ItemData);
	return TargetInventoryEntry.Condition < MaxCondition
		&& Items.IsValidIndex(FindMatchingItemIndex(TargetInventoryEntry))
		&& Items.IsValidIndex(FindSimilarMendItemIndex(TargetInventoryEntry));
}

bool UProtoInventoryComponent::CanUseSimilarItemToMendWithSource(
	const FProtoInventoryEntry& TargetInventoryEntry,
	const FProtoInventoryEntry& SourceInventoryEntry) const
{
	if (!DoesOwnerHaveSimilarItemMendingPerk()
		|| !IsValid(TargetInventoryEntry.ItemData)
		|| !IsValid(SourceInventoryEntry.ItemData)
		|| TargetInventoryEntry.Condition < 0.f
		|| GetMaxCondition(TargetInventoryEntry.ItemData) <= 0.f)
	{
		return false;
	}

	const int32 TargetIndex = FindMatchingItemIndex(TargetInventoryEntry);
	const int32 SourceIndex = FindMatchingItemIndex(SourceInventoryEntry);
	if (!Items.IsValidIndex(TargetIndex) || !Items.IsValidIndex(SourceIndex) || TargetIndex == SourceIndex)
	{
		return false;
	}

	return TargetInventoryEntry.Condition < GetMaxCondition(TargetInventoryEntry.ItemData)
		&& SourceInventoryEntry.Condition > 0.f
		&& AreSimilarMendItems(TargetInventoryEntry.ItemData, SourceInventoryEntry.ItemData);
}

TArray<FProtoInventoryEntry> UProtoInventoryComponent::GetSimilarMendSourceEntries(const FProtoInventoryEntry& TargetInventoryEntry) const
{
	TArray<FProtoInventoryEntry> SourceEntries;
	if (!DoesOwnerHaveSimilarItemMendingPerk()
		|| !IsValid(TargetInventoryEntry.ItemData)
		|| TargetInventoryEntry.Condition < 0.f
		|| TargetInventoryEntry.Condition >= GetMaxCondition(TargetInventoryEntry.ItemData))
	{
		return SourceEntries;
	}

	const int32 TargetIndex = FindMatchingItemIndex(TargetInventoryEntry);
	if (!Items.IsValidIndex(TargetIndex))
	{
		return SourceEntries;
	}

	for (int32 Index = 0; Index < Items.Num(); ++Index)
	{
		const FProtoInventoryEntry& SourceInventoryEntry = Items[Index];
		if (Index != TargetIndex
			&& SourceInventoryEntry.Quantity > 0
			&& SourceInventoryEntry.Condition > 0.f
			&& AreSimilarMendItems(TargetInventoryEntry.ItemData, SourceInventoryEntry.ItemData))
		{
			SourceEntries.Add(SourceInventoryEntry);
		}
	}

	return SourceEntries;
}

TArray<FProtoInventoryEntry> UProtoInventoryComponent::GetMendSourceEntriesForItem(const FProtoInventoryEntry& TargetInventoryEntry) const
{
	TArray<FProtoInventoryEntry> SourceEntries;
	if (!IsValid(TargetInventoryEntry.ItemData)
		|| TargetInventoryEntry.Condition < 0.f
		|| TargetInventoryEntry.Condition >= GetMaxCondition(TargetInventoryEntry.ItemData))
	{
		return SourceEntries;
	}

	const bool bTargetIsWeapon = IsValid(Cast<UProtoWeaponData>(TargetInventoryEntry.ItemData));
	const bool bTargetIsArmor = IsValid(Cast<UProtoArmorData>(TargetInventoryEntry.ItemData));
	if (!bTargetIsWeapon && !bTargetIsArmor)
	{
		return SourceEntries;
	}

	for (const FProtoInventoryEntry& InventoryEntry : Items)
	{
		UProtoProvisionData* ProvisionData = Cast<UProtoProvisionData>(InventoryEntry.ItemData);
		if (!IsValid(ProvisionData) || InventoryEntry.Quantity <= 0)
		{
			continue;
		}

		if ((bTargetIsWeapon && ProvisionData->MenderType == EProtoProvisionMenderType::Weapon)
			|| (bTargetIsArmor && ProvisionData->MenderType == EProtoProvisionMenderType::Armor))
		{
			SourceEntries.Add(InventoryEntry);
		}
	}

	SourceEntries.Append(GetSimilarMendSourceEntries(TargetInventoryEntry));
	return SourceEntries;
}

bool UProtoInventoryComponent::UseAddictionMenderOnDependency(UProtoActiveEffectComponent* ActiveEffectComponent,
	UProtoProvisionData* DependencyProvisionData)
{
	if (!IsValid(ActiveEffectComponent) || !IsValid(DependencyProvisionData))
	{
		return false;
	}

	UProtoProvisionData* AddictionMender = FindAddictionMenderProvision();
	if (!IsValid(AddictionMender))
	{
		return false;
	}

	const int32 MenderIndex = FindItemIndex(AddictionMender);
	if (!Items.IsValidIndex(MenderIndex) || Items[MenderIndex].Quantity <= 0)
	{
		return false;
	}

	if (!ActiveEffectComponent->CureDependency(DependencyProvisionData))
	{
		return false;
	}

	Items[MenderIndex].Quantity -= 1;
	if (Items[MenderIndex].Quantity <= 0)
	{
		UProtoItemData* RemovedMenderData = Items[MenderIndex].ItemData;
		Items.RemoveAt(MenderIndex);
		ClearQuickSlotsForMissingItem(RemovedMenderData);
	}

	BroadcastInventoryChanged();

	UE_LOG(LogTemp, Log, TEXT("Inventory used %s to cure dependency %s."),
		*AddictionMender->DisplayName.ToString(),
		*DependencyProvisionData->DisplayName.ToString());

	return true;
}

UProtoProvisionData* UProtoInventoryComponent::FindAddictionMenderProvision() const
{
	for (const FProtoInventoryEntry& InventoryEntry : Items)
	{
		UProtoProvisionData* ProvisionData = Cast<UProtoProvisionData>(InventoryEntry.ItemData);
		if (IsValid(ProvisionData)
			&& InventoryEntry.Quantity > 0
			&& ProvisionData->MenderType == EProtoProvisionMenderType::Addiction)
		{
			return ProvisionData;
		}
	}

	return nullptr;
}

bool UProtoInventoryComponent::UseFirstAidKitOnBodyPart(EProtoBodyPart BodyPart)
{
	if (!IsValid(OwningCharacter) || BodyPart == EProtoBodyPart::None)
	{
		return false;
	}

	UProtoProvisionData* FirstAidKit = FindFirstAidKitForBodyPart(BodyPart);
	if (!IsValid(FirstAidKit))
	{
		return false;
	}

	const int32 FirstAidKitIndex = FindItemIndex(FirstAidKit);
	if (!Items.IsValidIndex(FirstAidKitIndex) || Items[FirstAidKitIndex].Quantity <= 0)
	{
		return false;
	}

	const float RestoreAmount = GetBodyPartRestoreAmountForProvision(FirstAidKit, BodyPart);
	if (RestoreAmount <= 0.f || !OwningCharacter->RestoreBodyPartCondition(BodyPart, RestoreAmount))
	{
		return false;
	}

	Items[FirstAidKitIndex].Quantity -= 1;
	if (Items[FirstAidKitIndex].Quantity <= 0)
	{
		UProtoItemData* RemovedProvisionData = Items[FirstAidKitIndex].ItemData;
		Items.RemoveAt(FirstAidKitIndex);
		ClearQuickSlotsForMissingItem(RemovedProvisionData);
	}

	BroadcastInventoryChanged();

	UE_LOG(LogTemp, Log, TEXT("Inventory used first aid kit %s on body part %d for %.2f condition."),
		*GetNameSafe(FirstAidKit),
		static_cast<int32>(BodyPart),
		RestoreAmount);

	return true;
}

bool UProtoInventoryComponent::UseBodyMenderOnBodyPart(EProtoBodyPart BodyPart)
{
	if (!IsValid(OwningCharacter) || BodyPart == EProtoBodyPart::None)
	{
		return false;
	}

	UProtoProvisionData* BodyMender = FindBodyMenderProvision();
	if (!IsValid(BodyMender))
	{
		return false;
	}

	const int32 BodyMenderIndex = FindItemIndex(BodyMender);
	if (!Items.IsValidIndex(BodyMenderIndex) || Items[BodyMenderIndex].Quantity <= 0)
	{
		return false;
	}

	if (!OwningCharacter->UncrippleAllBodyParts())
	{
		return false;
	}

	Items[BodyMenderIndex].Quantity -= 1;
	if (Items[BodyMenderIndex].Quantity <= 0)
	{
		UProtoItemData* RemovedProvisionData = Items[BodyMenderIndex].ItemData;
		Items.RemoveAt(BodyMenderIndex);
		ClearQuickSlotsForMissingItem(RemovedProvisionData);
	}

	BroadcastInventoryChanged();

	UE_LOG(LogTemp, Log, TEXT("Inventory used body mender %s from selected body part %d."),
		*GetNameSafe(BodyMender),
		static_cast<int32>(BodyPart));

	return true;
}

UProtoProvisionData* UProtoInventoryComponent::FindFirstAidKitForBodyPart(EProtoBodyPart BodyPart) const
{
	if (!IsValid(OwningCharacter)
		|| BodyPart == EProtoBodyPart::None
		|| OwningCharacter->IsBodyPartCrippled(BodyPart)
		|| OwningCharacter->GetBodyPartCondition(BodyPart) >= OwningCharacter->GetMaxBodyPartCondition())
	{
		return nullptr;
	}

	for (const FProtoInventoryEntry& InventoryEntry : Items)
	{
		UProtoProvisionData* ProvisionData = Cast<UProtoProvisionData>(InventoryEntry.ItemData);
		if (IsValid(ProvisionData)
			&& InventoryEntry.Quantity > 0
			&& ProvisionData->bIsFirstAidKit
			&& GetBodyPartRestoreAmountForProvision(ProvisionData, BodyPart) > 0.f)
		{
			return ProvisionData;
		}
	}

	return nullptr;
}

UProtoProvisionData* UProtoInventoryComponent::FindBodyMenderProvision() const
{
	if (!IsValid(OwningCharacter))
	{
		return nullptr;
	}

	const bool bHasCrippledBodyPart =
		OwningCharacter->IsBodyPartCrippled(EProtoBodyPart::Head)
		|| OwningCharacter->IsBodyPartCrippled(EProtoBodyPart::Torso)
		|| OwningCharacter->IsBodyPartCrippled(EProtoBodyPart::LeftArm)
		|| OwningCharacter->IsBodyPartCrippled(EProtoBodyPart::RightArm)
		|| OwningCharacter->IsBodyPartCrippled(EProtoBodyPart::LeftLeg)
		|| OwningCharacter->IsBodyPartCrippled(EProtoBodyPart::RightLeg);
	if (!bHasCrippledBodyPart)
	{
		return nullptr;
	}

	for (const FProtoInventoryEntry& InventoryEntry : Items)
	{
		UProtoProvisionData* ProvisionData = Cast<UProtoProvisionData>(InventoryEntry.ItemData);
		if (IsValid(ProvisionData)
			&& InventoryEntry.Quantity > 0
			&& ProvisionData->MenderType == EProtoProvisionMenderType::Body)
		{
			return ProvisionData;
		}
	}

	return nullptr;
}

FProtoSavedInventoryState UProtoInventoryComponent::MakeSaveData() const
{
	FProtoSavedInventoryState SaveData;
	SaveData.Currency = Currency;
	SaveData.BackpackMax = BackpackMax;

	for (const FProtoInventoryEntry& Entry : Items)
	{
		if (!IsValid(Entry.ItemData) || Entry.Quantity <= 0)
		{
			continue;
		}

		FProtoSavedInventoryEntry SavedEntry;
		SavedEntry.ItemData = Entry.ItemData;
		SavedEntry.Quantity = Entry.Quantity;
		SavedEntry.LoadedAmmo = Entry.ClipAmmo;
		SavedEntry.Condition = Entry.Condition;
		SavedEntry.bUnpackedSpec = Entry.bUnpackedSpec;
		SaveData.Items.Add(SavedEntry);
	}

	for (const FProtoInventoryQuickSlot& QuickSlot : QuickSlots)
	{
		if (!IsValidQuickSlotIndex(QuickSlot.SlotIndex)
			|| !IsValid(QuickSlot.ItemData)
			|| !HasItem(QuickSlot.ItemData, 1))
		{
			continue;
		}

		FProtoSavedInventoryQuickSlot SavedQuickSlot;
		SavedQuickSlot.SlotIndex = QuickSlot.SlotIndex;
		SavedQuickSlot.ItemData = QuickSlot.ItemData;
		SaveData.QuickSlots.Add(SavedQuickSlot);
	}

	return SaveData;
}

void UProtoInventoryComponent::ApplySaveData(const FProtoSavedInventoryState& SaveData)
{
	Items.Reset();
	QuickSlots.Reset();
	Currency = FMath::Max(0, SaveData.Currency);
	BackpackMax = FMath::Max(0.f, SaveData.BackpackMax);

	for (const FProtoSavedInventoryEntry& SavedEntry : SaveData.Items)
	{
		UProtoItemData* LoadedItemData = SavedEntry.ItemData.LoadSynchronous();
		if (!IsValid(LoadedItemData) || SavedEntry.Quantity <= 0)
		{
			continue;
		}

		if (SavedEntry.bUnpackedSpec)
		{
			UProtoCollectibleData* CollectibleData = Cast<UProtoCollectibleData>(LoadedItemData);
			if (!IsValid(CollectibleData) || CollectibleData->CollectibleItemType != EProtoCollectibleItemType::Spec || HasUnpackedSpec(CollectibleData))
			{
				continue;
			}

			FProtoInventoryEntry UnpackedEntry;
			UnpackedEntry.ItemData = CollectibleData;
			UnpackedEntry.Quantity = 1;
			UnpackedEntry.ClipAmmo = INDEX_NONE;
			UnpackedEntry.Condition = -1.f;
			UnpackedEntry.bUnpackedSpec = true;
			Items.Add(UnpackedEntry);

			if (SavedEntry.Quantity > 1)
			{
				AddItemWithInstanceData(LoadedItemData, SavedEntry.Quantity - 1, SavedEntry.LoadedAmmo, SavedEntry.Condition);
			}
		}
		else
		{
			AddItemWithInstanceData(LoadedItemData, SavedEntry.Quantity, SavedEntry.LoadedAmmo, SavedEntry.Condition);
		}
	}

	for (const FProtoSavedInventoryQuickSlot& SavedQuickSlot : SaveData.QuickSlots)
	{
		UProtoItemData* LoadedItemData = SavedQuickSlot.ItemData.LoadSynchronous();
		if (IsValidQuickSlotIndex(SavedQuickSlot.SlotIndex)
			&& CanAssignQuickSlotItem(LoadedItemData)
			&& HasItem(LoadedItemData, 1))
		{
			FProtoInventoryQuickSlot QuickSlot;
			QuickSlot.SlotIndex = SavedQuickSlot.SlotIndex;
			QuickSlot.ItemData = LoadedItemData;
			QuickSlots.Add(QuickSlot);
		}
	}

	BroadcastInventoryChanged();
	OnCurrencyChanged.Broadcast(Currency);
	OnQuickSlotsChanged.Broadcast();
}

bool UProtoInventoryComponent::SetItemCondition(UProtoItemData* ItemData, float Condition)
{
	if (!IsValid(ItemData))
	{
		return false;
	}

	const float MaxCondition = GetMaxCondition(ItemData);
	if (MaxCondition <= 0.f)
	{
		return false;
	}

	const int32 ExistingIndex = FindItemIndex(ItemData);
	if (!Items.IsValidIndex(ExistingIndex))
	{
		return false;
	}

	Items[ExistingIndex].Condition = FMath::Clamp(Condition, 0.f, MaxCondition);
	BroadcastInventoryChanged();
	return true;
}

float UProtoInventoryComponent::GetItemCondition(UProtoItemData* ItemData) const
{
	const int32 ExistingIndex = FindItemIndex(ItemData);
	if (Items.IsValidIndex(ExistingIndex))
	{
		return Items[ExistingIndex].Condition;
	}

	return GetDefaultCondition(ItemData);
}

bool UProtoInventoryComponent::SetWeaponClipAmmo(UProtoItemData* ItemData, int32 ClipAmmo)
{
	if (!IsValid(ItemData))
	{
		return false;
	}

	const UProtoWeaponData* WeaponData = Cast<UProtoWeaponData>(ItemData);
	if (!IsValid(WeaponData) || !WeaponData->UsesAmmo())
	{
		return false;
	}

	const int32 ExistingIndex = FindItemIndex(ItemData);
	if (!Items.IsValidIndex(ExistingIndex))
	{
		return false;
	}

	Items[ExistingIndex].ClipAmmo = FMath::Clamp(ClipAmmo, 0, WeaponData->Capacity);
	BroadcastInventoryChanged();
	return true;
}

int32 UProtoInventoryComponent::CountAmmo(EProtoAmmoItemType AmmoItemType) const
{
	if (AmmoItemType == EProtoAmmoItemType::None)
	{
		return 0;
	}

	int32 AmmoCount = 0;
	for (const FProtoInventoryEntry& Entry : Items)
	{
		const UProtoResourceData* ResourceData = Cast<UProtoResourceData>(Entry.ItemData);
		if (IsValid(ResourceData)
			&& ResourceData->ResourceItemType == EProtoResourceItemType::Ammo
			&& ResourceData->AmmoItemType == AmmoItemType
			&& Entry.Quantity > 0)
		{
			AmmoCount += Entry.Quantity;
		}
	}

	return AmmoCount;
}

int32 UProtoInventoryComponent::RemoveAmmo(EProtoAmmoItemType AmmoItemType, int32 Quantity)
{
	if (AmmoItemType == EProtoAmmoItemType::None || Quantity <= 0)
	{
		return 0;
	}

	int32 RemainingToRemove = Quantity;
	int32 RemovedQuantity = 0;

	for (int32 Index = Items.Num() - 1; Index >= 0 && RemainingToRemove > 0; --Index)
	{
		const UProtoResourceData* ResourceData = Cast<UProtoResourceData>(Items[Index].ItemData);
		if (!IsValid(ResourceData)
			|| ResourceData->ResourceItemType != EProtoResourceItemType::Ammo
			|| ResourceData->AmmoItemType != AmmoItemType
			|| Items[Index].Quantity <= 0)
		{
			continue;
		}

		const int32 QuantityFromEntry = FMath::Min(Items[Index].Quantity, RemainingToRemove);
		Items[Index].Quantity -= QuantityFromEntry;
		RemainingToRemove -= QuantityFromEntry;
		RemovedQuantity += QuantityFromEntry;

		if (Items[Index].Quantity <= 0)
		{
			Items.RemoveAt(Index);
		}
	}

	if (RemovedQuantity > 0)
	{
		BroadcastInventoryChanged();
	}

	return RemovedQuantity;
}

bool UProtoInventoryComponent::AddCurrency(int32 Amount)
{
	if (Amount <= 0)
	{
		return false;
	}

	Currency += Amount;
	OnCurrencyChanged.Broadcast(Currency);

	UE_LOG(LogTemp, Log, TEXT("Inventory added %d currency. Currency=%d."), Amount, Currency);
	return true;
}

bool UProtoInventoryComponent::RemoveCurrency(int32 Amount)
{
	if (Amount <= 0 || Currency < Amount)
	{
		return false;
	}

	Currency -= Amount;
	OnCurrencyChanged.Broadcast(Currency);
	return true;
}

void UProtoInventoryComponent::SetBackpackMax(float NewBackpackMax)
{
	BackpackMax = FMath::Max(0.f, NewBackpackMax);
	BroadcastInventoryChanged();
}

void UProtoInventoryComponent::RecalculateBackpack()
{
	float NewBackpack = 0.f;
	for (const FProtoInventoryEntry& Entry : Items)
	{
		if (IsValid(Entry.ItemData) && Entry.Quantity > 0 && !Entry.bUnpackedSpec)
		{
			NewBackpack += Entry.ItemData->Weight * static_cast<float>(Entry.Quantity);
		}
	}

	Backpack = NewBackpack;
}

void UProtoInventoryComponent::BroadcastInventoryChanged()
{
	RecalculateBackpack();
	OnInventoryChanged.Broadcast();
	OnBackpackChanged.Broadcast(Backpack, BackpackMax);

	if (IsValid(OwningCharacter))
	{
		OwningCharacter->HandleBackpackChanged(Backpack, BackpackMax);
	}
}

int32 UProtoInventoryComponent::FindItemIndex(UProtoItemData* ItemData) const
{
	if (!IsValid(ItemData))
	{
		return INDEX_NONE;
	}

	const bool bLookingForSpec = IsSpecItem(ItemData);
	int32 UnpackedSpecIndex = INDEX_NONE;
	for (int32 Index = 0; Index < Items.Num(); ++Index)
	{
		if (Items[Index].ItemData == ItemData)
		{
			if (bLookingForSpec && Items[Index].bUnpackedSpec)
			{
				UnpackedSpecIndex = Index;
				continue;
			}

			return Index;
		}
	}

	return UnpackedSpecIndex;
}

int32 UProtoInventoryComponent::FindMatchingItemIndex(const FProtoInventoryEntry& InventoryEntry) const
{
	if (!IsValid(InventoryEntry.ItemData))
	{
		return INDEX_NONE;
	}

	for (int32 Index = 0; Index < Items.Num(); ++Index)
	{
		if (InventoryEntriesMatch(Items[Index], InventoryEntry))
		{
			return Index;
		}
	}

	return INDEX_NONE;
}

bool UProtoInventoryComponent::CanStackItem(UProtoItemData* ItemData)
{
	if (!IsValid(ItemData))
	{
		return false;
	}

	if (const UProtoWeaponData* WeaponData = Cast<UProtoWeaponData>(ItemData))
	{
		return !WeaponData->UsesAmmo() && WeaponData->MaxCondition <= 0.f;
	}

	if (const UProtoArmorData* ArmorData = Cast<UProtoArmorData>(ItemData))
	{
		return ArmorData->MaxCondition <= 0.f;
	}

	return true;
}

bool UProtoInventoryComponent::InventoryEntriesMatch(const FProtoInventoryEntry& A, const FProtoInventoryEntry& B)
{
	if (A.ItemData != B.ItemData)
	{
		return false;
	}

	if (IsSpecItem(A.ItemData) && A.bUnpackedSpec != B.bUnpackedSpec)
	{
		return false;
	}

	if (!CanStackItem(A.ItemData))
	{
		return A.ClipAmmo == B.ClipAmmo && FMath::IsNearlyEqual(A.Condition, B.Condition, 0.01f);
	}

	return true;
}

bool UProtoInventoryComponent::IsSpecItem(UProtoItemData* ItemData)
{
	const UProtoCollectibleData* CollectibleData = Cast<UProtoCollectibleData>(ItemData);
	return IsValid(CollectibleData) && CollectibleData->CollectibleItemType == EProtoCollectibleItemType::Spec;
}

int32 UProtoInventoryComponent::GetDefaultClipAmmo(UProtoItemData* ItemData)
{
	const UProtoWeaponData* WeaponData = Cast<UProtoWeaponData>(ItemData);
	if (!IsValid(WeaponData) || !WeaponData->UsesAmmo())
	{
		return INDEX_NONE;
	}

	return WeaponData->bStartWithFullClip ? WeaponData->Capacity : 0;
}

float UProtoInventoryComponent::GetDefaultCondition(UProtoItemData* ItemData)
{
	if (const UProtoWeaponData* WeaponData = Cast<UProtoWeaponData>(ItemData))
	{
		return WeaponData->MaxCondition > 0.f ? FMath::Clamp(WeaponData->StartingCondition, 0.f, WeaponData->MaxCondition) : -1.f;
	}

	if (const UProtoArmorData* ArmorData = Cast<UProtoArmorData>(ItemData))
	{
		return ArmorData->MaxCondition > 0.f ? FMath::Clamp(ArmorData->StartingCondition, 0.f, ArmorData->MaxCondition) : -1.f;
	}

	return -1.f;
}

float UProtoInventoryComponent::GetMaxCondition(UProtoItemData* ItemData)
{
	if (const UProtoWeaponData* WeaponData = Cast<UProtoWeaponData>(ItemData))
	{
		return WeaponData->MaxCondition;
	}

	if (const UProtoArmorData* ArmorData = Cast<UProtoArmorData>(ItemData))
	{
		return ArmorData->MaxCondition;
	}

	return 0.f;
}

bool UProtoInventoryComponent::IsValidQuickSlotIndex(int32 SlotIndex) const
{
	return SlotIndex >= 0 && SlotIndex < MaxQuickSlots;
}

bool UProtoInventoryComponent::CanAssignQuickSlotItem(UProtoItemData* ItemData) const
{
	if (!IsValid(ItemData) || !ItemData->bShowInInventoryMenu)
	{
		return false;
	}

	switch (ItemData->ItemCategory)
	{
	case EProtoItemCategory::Weapon:
	case EProtoItemCategory::Provision:
		return true;
	case EProtoItemCategory::Armor:
	case EProtoItemCategory::Collectible:
	case EProtoItemCategory::Resource:
	case EProtoItemCategory::None:
	default:
		return false;
	}
}

bool UProtoInventoryComponent::DoesOwnerHaveSimilarItemMendingPerk() const
{
	const APawn* OwnerPawn = Cast<APawn>(OwningCharacter);
	const AProtoPlayerState* ProtoPlayerState = IsValid(OwnerPawn)
		? OwnerPawn->GetPlayerState<AProtoPlayerState>()
		: nullptr;
	const UProtoPerkComponent* PerkComponent = IsValid(ProtoPlayerState)
		? ProtoPlayerState->GetPerkComponent()
		: nullptr;
	return IsValid(PerkComponent) && PerkComponent->CanMendItemsWithSimilarItems();
}

bool UProtoInventoryComponent::AreSimilarMendItems(UProtoItemData* TargetItemData, UProtoItemData* SourceItemData) const
{
	if (!IsValid(TargetItemData) || !IsValid(SourceItemData))
	{
		return false;
	}

	const UProtoWeaponData* TargetWeaponData = Cast<UProtoWeaponData>(TargetItemData);
	const UProtoWeaponData* SourceWeaponData = Cast<UProtoWeaponData>(SourceItemData);
	if (IsValid(TargetWeaponData) || IsValid(SourceWeaponData))
	{
		return IsValid(TargetWeaponData)
			&& IsValid(SourceWeaponData)
			&& SourceWeaponData->WeaponItemType == TargetWeaponData->WeaponItemType;
	}

	const UProtoArmorData* TargetArmorData = Cast<UProtoArmorData>(TargetItemData);
	const UProtoArmorData* SourceArmorData = Cast<UProtoArmorData>(SourceItemData);
	if (!IsValid(TargetArmorData) || !IsValid(SourceArmorData) || SourceArmorData->ArmorSlot != TargetArmorData->ArmorSlot)
	{
		return false;
	}

	if (TargetArmorData->ArmorSlot == EProtoArmorSlot::Headwear)
	{
		return SourceArmorData->HeadwearType == TargetArmorData->HeadwearType;
	}

	if (TargetArmorData->ArmorSlot == EProtoArmorSlot::Body || TargetArmorData->ArmorSlot == EProtoArmorSlot::FullBody)
	{
		return SourceArmorData->BodyArmorType == TargetArmorData->BodyArmorType;
	}

	return false;
}

int32 UProtoInventoryComponent::FindSimilarMendItemIndex(const FProtoInventoryEntry& TargetInventoryEntry) const
{
	if (!IsValid(TargetInventoryEntry.ItemData))
	{
		return INDEX_NONE;
	}

	const int32 TargetIndex = FindMatchingItemIndex(TargetInventoryEntry);
	if (!Items.IsValidIndex(TargetIndex))
	{
		return INDEX_NONE;
	}

	if (!IsValid(Cast<UProtoWeaponData>(TargetInventoryEntry.ItemData))
		&& !IsValid(Cast<UProtoArmorData>(TargetInventoryEntry.ItemData)))
	{
		return INDEX_NONE;
	}

	for (int32 Index = 0; Index < Items.Num(); ++Index)
	{
		if (Index == TargetIndex || !IsValid(Items[Index].ItemData) || Items[Index].Quantity <= 0)
		{
			continue;
		}

		if (AreSimilarMendItems(TargetInventoryEntry.ItemData, Items[Index].ItemData))
		{
			return Index;
		}
	}

	return INDEX_NONE;
}

float UProtoInventoryComponent::GetBodyPartRestoreAmountForProvision(const UProtoProvisionData* ProvisionData, EProtoBodyPart BodyPart) const
{
	if (!IsValid(ProvisionData) || BodyPart == EProtoBodyPart::None)
	{
		return 0.f;
	}

	for (const FProtoProvisionBodyPartEffect& BodyPartEffect : ProvisionData->BodyPartEffects)
	{
		if (BodyPartEffect.BodyPart == BodyPart && BodyPartEffect.RestoreAmount > 0.f)
		{
			return BodyPartEffect.RestoreAmount;
		}
	}

	return FMath::Max(0.f, ProvisionData->AllBodyPartsRestoreAmount);
}

void UProtoInventoryComponent::ClearQuickSlotsForMissingItem(UProtoItemData* ItemData)
{
	if (!IsValid(ItemData) || HasItem(ItemData, 1))
	{
		return;
	}

	const int32 RemovedCount = QuickSlots.RemoveAll([ItemData](const FProtoInventoryQuickSlot& QuickSlot)
	{
		return QuickSlot.ItemData == ItemData;
	});

	if (RemovedCount > 0)
	{
		OnQuickSlotsChanged.Broadcast();
	}
}

void UProtoInventoryComponent::QueueInventoryGameplayMessage(const FText& Message) const
{
	if (Message.IsEmpty())
	{
		return;
	}

	if (const APawn* OwnerPawn = Cast<APawn>(OwningCharacter))
	{
		if (AProtoPlayerController* ProtoPlayerController = Cast<AProtoPlayerController>(OwnerPawn->GetController()))
		{
			ProtoPlayerController->QueueGameplayPopupMessage(Message);
		}
	}
}
