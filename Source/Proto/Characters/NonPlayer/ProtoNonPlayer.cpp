// Sarillo Creative Co.


#include "ProtoNonPlayer.h"

#include "Characters/Components/ProtoBehaviorComponent.h"
#include "Characters/Components/ProtoInventoryComponent.h"
#include "Characters/Components/ProtoEquipmentComponent.h"
#include "Characters/Player/Components/ProtoAppearanceComponent.h"
#include "Characters/Player/Components/ProtoProgressionComponent.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Contact/ProtoContactableComponent.h"
#include "Contact/ProtoContactTypes.h"
#include "Conversation/ProtoConversationComponent.h"
#include "Conversation/ProtoConversationData.h"
#include "Data/Appearance/ProtoAppearanceData.h"
#include "Data/World/ProtoBehaviorData.h"
#include "Data/World/ProtoEnemyData.h"
#include "Data/World/ProtoNonPlayerData.h"
#include "Data/Items/ProtoArmorData.h"
#include "Data/Items/ProtoResourceData.h"
#include "Data/Items/ProtoWeaponData.h"
#include "Data/Loot/ProtoLootTableData.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Characters/NonPlayer/Core/ProtoNonPlayerController.h"
#include "World/Vendors/ProtoVendorComponent.h"

namespace
{
void AddStartingAmmo(UProtoInventoryComponent* InventoryComponent, const FProtoNonPlayerStartingAmmo& StartingAmmo)
{
	if (IsValid(InventoryComponent) && IsValid(StartingAmmo.AmmoData) && StartingAmmo.Quantity > 0)
	{
		InventoryComponent->AddItem(StartingAmmo.AmmoData, StartingAmmo.Quantity);
	}
}

void RemoveStartingAmmo(UProtoInventoryComponent* InventoryComponent, const FProtoNonPlayerStartingAmmo& StartingAmmo)
{
	if (IsValid(InventoryComponent) && IsValid(StartingAmmo.AmmoData) && StartingAmmo.Quantity > 0)
	{
		InventoryComponent->RemoveItem(StartingAmmo.AmmoData, StartingAmmo.Quantity);
	}
}

int32 GetCurrentPlayerLevelForNonPlayer(const UWorld* World)
{
	const APlayerController* PlayerController = IsValid(World) ? World->GetFirstPlayerController() : nullptr;
	const AProtoPlayerState* PlayerState = IsValid(PlayerController) ? PlayerController->GetPlayerState<AProtoPlayerState>() : nullptr;
	const UProtoProgressionComponent* ProgressionComponent = IsValid(PlayerState) ? PlayerState->GetProgressionComponent() : nullptr;
	return IsValid(ProgressionComponent) ? ProgressionComponent->GetPlayerLevel() : 1;
}
}

AProtoNonPlayer::AProtoNonPlayer()
{
	PrimaryActorTick.bCanEverTick = false;
	
	GetCharacterMovement()->MaxWalkSpeed = 320.f;
	GetCharacterMovement()->MaxAcceleration = 1200.f;
	GetCharacterMovement()->GetNavMovementProperties()->bUseAccelerationForPaths = true;
	
	GetMesh()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	ContactableComponent = CreateDefaultSubobject<UProtoContactableComponent>("ContactableComponent");
	ConversationComponent = CreateDefaultSubobject<UProtoConversationComponent>("ConversationComponent");
	AppearanceComponent = CreateDefaultSubobject<UProtoAppearanceComponent>("AppearanceComponent");
	VendorComponent = CreateDefaultSubobject<UProtoVendorComponent>("VendorComponent");
}

void AProtoNonPlayer::BeginPlay()
{
	Super::BeginPlay();

	ApplyNonPlayerData();
	ApplyEnemyDataAppearance();
	ApplyStartingPossessions();

	if (UProtoInventoryComponent* NonPlayerInventory = GetInventoryComponent())
	{
		NonPlayerInventory->OnInventoryChanged.AddUniqueDynamic(this, &ThisClass::HandleInventoryChanged);
	}
}

void AProtoNonPlayer::Die(AActor* DeathInstigator)
{
	if (IsDead())
	{
		return;
	}

	Super::Die(DeathInstigator);

	if (bStopControllerMovementOnDeath && Controller)
	{
		Controller->StopMovement();
	}

	RemoveNonLootableStartingPossessions();
	AddDeathCurrencyLoot(EnemyData);
	ApplyEnemyCorpseLootRules(EnemyData);

	if (IsValid(ContactableComponent))
	{
		RefreshDeadContactState();
	}

	AwardKillExperience(DeathInstigator, EnemyData);
	ReportKillChallengeCredit(DeathInstigator, EnemyData, EProtoEnemyType::NonPlayer);
	RecordPlayerEnemyDeathEvent(DeathInstigator, EnemyData);

	K2_OnNonPlayerDied(DeathInstigator);

	UE_LOG(LogTemp, Log, TEXT("ProtoNonPlayer %s death behavior finished. HasLoot=%s."),
		*GetNameSafe(this),
		IsValid(GetInventoryComponent()) && GetInventoryComponent()->HasLoot() ? TEXT("true") : TEXT("false"));
}

UProtoBehaviorData* AProtoNonPlayer::GetBehaviorData() const
{
	return IsValid(NonPlayerData) ? NonPlayerData->BehaviorData : nullptr;
}

FName AProtoNonPlayer::GetWorldStateId() const
{
	return WorldStateId.IsNone() ? GetFName() : WorldStateId;
}

FProtoSavedCharacterActorState AProtoNonPlayer::MakeNonPlayerSaveData() const
{
	FProtoSavedCharacterActorState SaveData = MakeCharacterActorSaveData(GetWorldStateId());
	const AProtoNonPlayerController* NonPlayerController = Cast<AProtoNonPlayerController>(GetController());
	if (IsValid(NonPlayerController))
	{
		SaveData.bHasHostilePlayerMemory = NonPlayerController->HasHostilePlayerMemory();
		SaveData.LastKnownTargetLocation = NonPlayerController->GetLastKnownTargetLocation();
		SaveData.SavedBehaviorState = static_cast<uint8>(NonPlayerController->GetBehaviorState());
	}
	if (IsValid(VendorComponent))
	{
		SaveData.VendorState = VendorComponent->MakeSaveData();
	}

	return SaveData;
}

void AProtoNonPlayer::ApplyNonPlayerSaveData(const FProtoSavedCharacterActorState& SaveData)
{
	ApplyCharacterActorSaveData(SaveData);
	if (IsDead())
	{
		RefreshDeadContactState();
		return;
	}

	if (IsValid(VendorComponent))
	{
		VendorComponent->ApplySaveData(SaveData.VendorState);
	}

	if (SaveData.bHasHostilePlayerMemory)
	{
		if (AProtoNonPlayerController* NonPlayerController = Cast<AProtoNonPlayerController>(GetController()))
		{
			NonPlayerController->RestoreHostilePlayerMemory(
				SaveData.LastKnownTargetLocation,
				static_cast<EProtoNonPlayerBehaviorState>(SaveData.SavedBehaviorState));
		}
	}
}

void AProtoNonPlayer::ApplyNonPlayerData()
{
	if (!IsValid(NonPlayerData))
	{
		return;
	}

	if (IsValid(NonPlayerData->EnemyData))
	{
		EnemyData = NonPlayerData->EnemyData;
	}

	if (IsValid(ContactableComponent))
	{
		ContactableComponent->SetContactableData(NonPlayerData->ContactableData);
	}

	if (IsValid(ConversationComponent))
	{
		ConversationComponent->SetConversationData(NonPlayerData->ConversationData);
		ConversationComponent->SetCanStartConversation(IsValid(NonPlayerData->ConversationData.Get()));
	}

	if (IsValid(VendorComponent))
	{
		VendorComponent->SetVendorData(NonPlayerData->VendorData, true);
	}

	if (UCharacterMovementComponent* MovementComponent = GetCharacterMovement())
	{
		MovementComponent->MaxWalkSpeed = FMath::Max(0.f, NonPlayerData->WalkSpeed);
		MovementComponent->MaxAcceleration = FMath::Max(0.f, NonPlayerData->Acceleration);
	}

	if (UProtoBehaviorComponent* CharacterBehavior = GetBehaviorComponent())
	{
		CharacterBehavior->SetBehaviorData(NonPlayerData->BehaviorData);
	}

	UE_LOG(LogTemp, Log, TEXT("ProtoNonPlayer %s applied nonplayer data: %s."),
		*GetNameSafe(this),
		*GetNameSafe(NonPlayerData));
}

void AProtoNonPlayer::ApplyEnemyDataAppearance()
{
	if (!IsValid(AppearanceComponent))
	{
		return;
	}

	if (IsValid(NonPlayerData) && IsValid(NonPlayerData->AppearanceData))
	{
		AppearanceComponent->SetAppearanceData(NonPlayerData->AppearanceData);
		return;
	}

	if (IsValid(EnemyData) && IsValid(EnemyData->AppearanceData.Get()))
	{
		AppearanceComponent->SetAppearanceData(EnemyData->AppearanceData);
	}
}

void AProtoNonPlayer::ApplyStartingPossessions()
{
	if (bStartingPossessionsApplied || !IsValid(NonPlayerData))
	{
		return;
	}

	UProtoInventoryComponent* NonPlayerInventory = GetInventoryComponent();
	UProtoEquipmentComponent* NonPlayerEquipment = GetEquipmentComponent();

	if (IsValid(NonPlayerInventory))
	{
		if (NonPlayerData->StartingCurrency > 0)
		{
			NonPlayerInventory->AddCurrency(NonPlayerData->StartingCurrency);
		}

		for (const FProtoNonPlayerStartingItem& StartingItem : NonPlayerData->StartingItems)
		{
			if (IsValid(StartingItem.ItemData) && StartingItem.Quantity > 0)
			{
				NonPlayerInventory->AddItemWithInstanceData(
					StartingItem.ItemData,
					StartingItem.Quantity,
					INDEX_NONE,
					StartingItem.Condition);
			}
		}

		const int32 PlayerLevel = GetCurrentPlayerLevelForNonPlayer(GetWorld());
		TArray<UProtoLootTableData*> LootTableData;
		LootTableData.Reserve(NonPlayerData->StartingLootTables.Num());
		for (const TObjectPtr<UProtoLootTableData>& LootTable : NonPlayerData->StartingLootTables)
		{
			if (IsValid(LootTable.Get()))
			{
				LootTableData.Add(LootTable.Get());
			}
		}
		UProtoLootTableData::AddLootTablesToInventory(NonPlayerInventory, LootTableData, PlayerLevel);

		AddStartingAmmo(NonPlayerInventory, NonPlayerData->SmallIronAmmo);
		AddStartingAmmo(NonPlayerInventory, NonPlayerData->BigIronAmmo);
		AddStartingAmmo(NonPlayerInventory, NonPlayerData->SlugsAmmo);

		if (NonPlayerData->bAddEquippedItemsToInventory)
		{
			if (IsValid(NonPlayerData->StartingWeapon))
			{
				NonPlayerInventory->AddItem(NonPlayerData->StartingWeapon, 1);
			}

			if (IsValid(NonPlayerData->StartingFullBodyArmor))
			{
				NonPlayerInventory->AddItem(NonPlayerData->StartingFullBodyArmor, 1);
			}
			else
			{
				if (IsValid(NonPlayerData->StartingBodyArmor))
				{
					NonPlayerInventory->AddItem(NonPlayerData->StartingBodyArmor, 1);
				}

				if (IsValid(NonPlayerData->StartingHeadwear))
				{
					NonPlayerInventory->AddItem(NonPlayerData->StartingHeadwear, 1);
				}
			}
		}
	}

	if (IsValid(NonPlayerEquipment))
	{
		if (IsValid(NonPlayerData->StartingWeapon))
		{
			NonPlayerEquipment->EquipWeapon(NonPlayerData->StartingWeapon);
		}

		if (IsValid(NonPlayerData->StartingFullBodyArmor))
		{
			NonPlayerEquipment->EquipArmor(NonPlayerData->StartingFullBodyArmor);
		}
		else
		{
			if (IsValid(NonPlayerData->StartingBodyArmor))
			{
				NonPlayerEquipment->EquipArmor(NonPlayerData->StartingBodyArmor);
			}

			if (IsValid(NonPlayerData->StartingHeadwear))
			{
				NonPlayerEquipment->EquipArmor(NonPlayerData->StartingHeadwear);
			}
		}
	}

	bStartingPossessionsApplied = true;

	UE_LOG(LogTemp, Log, TEXT("ProtoNonPlayer %s applied starting possessions from %s."),
		*GetNameSafe(this),
		*GetNameSafe(NonPlayerData));
}

void AProtoNonPlayer::RemoveNonLootableStartingPossessions()
{
	if (!IsValid(NonPlayerData))
	{
		return;
	}

	UProtoInventoryComponent* NonPlayerInventory = GetInventoryComponent();
	if (!IsValid(NonPlayerInventory))
	{
		return;
	}

	if (!NonPlayerData->bStartingCurrencyLootableOnDeath && NonPlayerData->StartingCurrency > 0)
	{
		const int32 CurrencyToRemove = FMath::Min(NonPlayerInventory->GetCurrency(), NonPlayerData->StartingCurrency);
		if (CurrencyToRemove > 0)
		{
			NonPlayerInventory->RemoveCurrency(CurrencyToRemove);
		}
	}

	if (!NonPlayerData->bStartingItemsLootableOnDeath)
	{
		for (const FProtoNonPlayerStartingItem& StartingItem : NonPlayerData->StartingItems)
		{
			if (IsValid(StartingItem.ItemData) && StartingItem.Quantity > 0)
			{
				NonPlayerInventory->RemoveItem(StartingItem.ItemData, StartingItem.Quantity);
			}
		}

		RemoveStartingAmmo(NonPlayerInventory, NonPlayerData->SmallIronAmmo);
		RemoveStartingAmmo(NonPlayerInventory, NonPlayerData->BigIronAmmo);
		RemoveStartingAmmo(NonPlayerInventory, NonPlayerData->SlugsAmmo);
	}

	if (!NonPlayerData->bEquippedItemsLootableOnDeath && NonPlayerData->bAddEquippedItemsToInventory)
	{
		if (IsValid(NonPlayerData->StartingWeapon))
		{
			NonPlayerInventory->RemoveItem(NonPlayerData->StartingWeapon, 1);
		}

		if (IsValid(NonPlayerData->StartingFullBodyArmor))
		{
			NonPlayerInventory->RemoveItem(NonPlayerData->StartingFullBodyArmor, 1);
		}
		else
		{
			if (IsValid(NonPlayerData->StartingBodyArmor))
			{
				NonPlayerInventory->RemoveItem(NonPlayerData->StartingBodyArmor, 1);
			}

			if (IsValid(NonPlayerData->StartingHeadwear))
			{
				NonPlayerInventory->RemoveItem(NonPlayerData->StartingHeadwear, 1);
			}
		}
	}
}

void AProtoNonPlayer::HandleInventoryChanged()
{
	if (IsDead())
	{
		RefreshDeadContactState();
	}
}

void AProtoNonPlayer::RefreshDeadContactState()
{
	if (!IsValid(ContactableComponent))
	{
		return;
	}

	const bool bHasLoot = IsValid(GetInventoryComponent()) && GetInventoryComponent()->HasLoot();
	const bool bCanLootCorpse = bHasLoot && CanEnemyCorpseBeLooted(EnemyData);
	ContactableComponent->SetRuntimeContactInfo(
		EProtoContactableType::NonPlayer,
		ContactableComponent->GetDisplayName(),
		bCanLootCorpse ? GetEnemyCorpseContactActionText(EnemyData) : FText::GetEmpty(),
		FText::GetEmpty(),
		bCanLootCorpse);
}
