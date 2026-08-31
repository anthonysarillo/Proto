// Sarillo Creative Co.

#include "Characters/Creature/ProtoCreature.h"

#include "Characters/Components/ProtoBehaviorComponent.h"
#include "Characters/Components/ProtoEquipmentComponent.h"
#include "Characters/Components/ProtoInventoryComponent.h"
#include "Characters/Player/Components/ProtoProgressionComponent.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Contact/ProtoContactableComponent.h"
#include "Contact/ProtoContactableData.h"
#include "Contact/ProtoContactTypes.h"
#include "Components/CapsuleComponent.h"
#include "Data/Items/ProtoItemData.h"
#include "Data/Items/ProtoWeaponData.h"
#include "Data/Loot/ProtoLootTableData.h"
#include "Data/World/ProtoCreatureData.h"
#include "Data/World/ProtoEnemyData.h"
#include "Engine/EngineTypes.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Characters/NonPlayer/Core/ProtoNonPlayerController.h"

namespace
{
int32 GetCurrentPlayerLevelForCreature(const UWorld* World)
{
	const APlayerController* PlayerController = IsValid(World) ? World->GetFirstPlayerController() : nullptr;
	const AProtoPlayerState* PlayerState = IsValid(PlayerController) ? PlayerController->GetPlayerState<AProtoPlayerState>() : nullptr;
	const UProtoProgressionComponent* ProgressionComponent = IsValid(PlayerState) ? PlayerState->GetProgressionComponent() : nullptr;
	return IsValid(ProgressionComponent) ? ProgressionComponent->GetPlayerLevel() : 1;
}
}

AProtoCreature::AProtoCreature()
{
	PrimaryActorTick.bCanEverTick = false;

	AIControllerClass = AProtoNonPlayerController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	GetCharacterMovement()->GetNavMovementProperties()->bUseAccelerationForPaths = true;
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	GetMesh()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	ContactableComponent = CreateDefaultSubobject<UProtoContactableComponent>("ContactableComponent");
}

void AProtoCreature::BeginPlay()
{
	Super::BeginPlay();

	ApplyCreatureData();
	ApplyStartingLoot();

	if (UProtoInventoryComponent* CreatureInventory = GetInventoryComponent())
	{
		CreatureInventory->OnInventoryChanged.AddUniqueDynamic(this, &ThisClass::HandleInventoryChanged);
	}

	if (UProtoBehaviorComponent* CharacterBehavior = GetBehaviorComponent())
	{
		CharacterBehavior->SetBehaviorData(BehaviorData);
	}

	if (!IsValid(ContactableComponent))
	{
		return;
	}

	if (IsValid(ContactableComponent->GetContactableData()))
	{
		ContactableComponent->ApplyContactableData();
		return;
	}

	if (!bAllowContact)
	{
		const FText CreatureName = IsValid(EnemyData) && !EnemyData->DisplayName.IsEmpty()
			? EnemyData->DisplayName
			: NSLOCTEXT("ProtoCreature", "DefaultCreatureName", "Creature");
		ContactableComponent->SetRuntimeContactInfo(
			EProtoContactableType::Creature,
			CreatureName,
			FText::GetEmpty(),
			FText::GetEmpty(),
			false);
	}
	else
	{
		const FText CreatureName = IsValid(EnemyData) && !EnemyData->DisplayName.IsEmpty()
			? EnemyData->DisplayName
			: NSLOCTEXT("ProtoCreature", "DefaultCreatureName", "Creature");
		ContactableComponent->SetRuntimeContactInfo(
			EProtoContactableType::Creature,
			CreatureName,
			NSLOCTEXT("ProtoCreature", "DefaultCreatureContactAction", "E) Contact"),
			FText::GetEmpty(),
			true);
	}
}

void AProtoCreature::ApplyCreatureData()
{
	if (!IsValid(CreatureData))
	{
		return;
	}

	if (!IsValid(EnemyData) && IsValid(CreatureData->EnemyData))
	{
		EnemyData = CreatureData->EnemyData;
	}

	if (!IsValid(BehaviorData) && IsValid(CreatureData->BehaviorData))
	{
		BehaviorData = CreatureData->BehaviorData;
	}

	if (IsValid(ContactableComponent) && IsValid(CreatureData->ContactableData))
	{
		ContactableComponent->SetContactableData(CreatureData->ContactableData);
	}

	bAllowContact = bAllowContact || CreatureData->bAllowContact;

	if (UCharacterMovementComponent* MovementComponent = GetCharacterMovement())
	{
		MovementComponent->MaxWalkSpeed = FMath::Max(0.f, CreatureData->WalkSpeed);
		MovementComponent->MaxAcceleration = FMath::Max(0.f, CreatureData->Acceleration);
	}

	if (IsValid(CreatureData->NaturalWeaponData.Get()))
	{
		if (UProtoEquipmentComponent* CreatureEquipment = GetEquipmentComponent())
		{
			CreatureEquipment->EquipWeapon(CreatureData->NaturalWeaponData);
		}
	}

	UE_LOG(LogTemp, Log, TEXT("ProtoCreature %s applied creature data: %s."),
		*GetNameSafe(this),
		*GetNameSafe(CreatureData));
}

void AProtoCreature::ApplyStartingLoot()
{
	if (bStartingLootApplied || !IsValid(CreatureData))
	{
		return;
	}

	UProtoInventoryComponent* CreatureInventory = GetInventoryComponent();
	if (!IsValid(CreatureInventory))
	{
		return;
	}

	if (CreatureData->StartingCurrency > 0)
	{
		CreatureInventory->AddCurrency(CreatureData->StartingCurrency);
	}

	for (const FProtoCreatureLootItem& LootItem : CreatureData->StartingLoot)
	{
		if (IsValid(LootItem.ItemData.Get()) && LootItem.Quantity > 0)
		{
			CreatureInventory->AddItemWithInstanceData(
				LootItem.ItemData,
				LootItem.Quantity,
				INDEX_NONE,
				LootItem.Condition);
		}
	}

	const int32 PlayerLevel = GetCurrentPlayerLevelForCreature(GetWorld());
	TArray<UProtoLootTableData*> LootTableData;
	LootTableData.Reserve(CreatureData->StartingLootTables.Num());
	for (const TObjectPtr<UProtoLootTableData>& LootTable : CreatureData->StartingLootTables)
	{
		if (IsValid(LootTable.Get()))
		{
			LootTableData.Add(LootTable.Get());
		}
	}
	UProtoLootTableData::AddLootTablesToInventory(CreatureInventory, LootTableData, PlayerLevel);

	bStartingLootApplied = true;
}

void AProtoCreature::Die(AActor* DeathInstigator)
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

	if (IsValid(CreatureData) && !CreatureData->bStartingCurrencyLootableOnDeath && CreatureData->StartingCurrency > 0)
	{
		if (UProtoInventoryComponent* CreatureInventory = GetInventoryComponent())
		{
			const int32 CurrencyToRemove = FMath::Min(CreatureInventory->GetCurrency(), CreatureData->StartingCurrency);
			if (CurrencyToRemove > 0)
			{
				CreatureInventory->RemoveCurrency(CurrencyToRemove);
			}
		}
	}

	if (IsValid(CreatureData) && !CreatureData->bStartingLootAvailableOnDeath)
	{
		if (UProtoInventoryComponent* CreatureInventory = GetInventoryComponent())
		{
			for (const FProtoCreatureLootItem& LootItem : CreatureData->StartingLoot)
			{
				if (IsValid(LootItem.ItemData.Get()) && LootItem.Quantity > 0)
				{
					CreatureInventory->RemoveItem(LootItem.ItemData, LootItem.Quantity);
				}
			}
		}
	}

	AddDeathCurrencyLoot(EnemyData);
	ApplyEnemyCorpseLootRules(EnemyData);

	if (IsValid(ContactableComponent))
	{
		RefreshDeadContactState();
	}

	AwardKillExperience(DeathInstigator, EnemyData);
	ReportKillChallengeCredit(DeathInstigator, EnemyData, EProtoEnemyType::Creature);
	RecordPlayerEnemyDeathEvent(DeathInstigator, EnemyData);

	K2_OnCreatureDied(DeathInstigator);

	UE_LOG(LogTemp, Log, TEXT("ProtoCreature %s death behavior finished. HasLoot=%s."),
		*GetNameSafe(this),
		IsValid(GetInventoryComponent()) && GetInventoryComponent()->HasLoot() ? TEXT("true") : TEXT("false"));
}

FName AProtoCreature::GetWorldStateId() const
{
	return WorldStateId.IsNone() ? GetFName() : WorldStateId;
}

FProtoSavedCharacterActorState AProtoCreature::MakeCreatureSaveData() const
{
	FProtoSavedCharacterActorState SaveData = MakeCharacterActorSaveData(GetWorldStateId());
	const AProtoNonPlayerController* NonPlayerController = Cast<AProtoNonPlayerController>(GetController());
	if (IsValid(NonPlayerController))
	{
		SaveData.bHasHostilePlayerMemory = NonPlayerController->HasHostilePlayerMemory();
		SaveData.LastKnownTargetLocation = NonPlayerController->GetLastKnownTargetLocation();
		SaveData.SavedBehaviorState = static_cast<uint8>(NonPlayerController->GetBehaviorState());
	}

	return SaveData;
}

void AProtoCreature::ApplyCreatureSaveData(const FProtoSavedCharacterActorState& SaveData)
{
	ApplyCharacterActorSaveData(SaveData);
	if (IsDead())
	{
		RefreshDeadContactState();
		return;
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

void AProtoCreature::HandleInventoryChanged()
{
	if (IsDead())
	{
		RefreshDeadContactState();
	}
}

void AProtoCreature::RefreshDeadContactState()
{
	if (!IsValid(ContactableComponent))
	{
		return;
	}

	const bool bHasLoot = IsValid(GetInventoryComponent()) && GetInventoryComponent()->HasLoot();
	const bool bCanLootCorpse = bHasLoot && CanEnemyCorpseBeLooted(EnemyData);
	const FText CreatureName = IsValid(EnemyData) && !EnemyData->DisplayName.IsEmpty()
		? EnemyData->DisplayName
		: ContactableComponent->GetDisplayName();
	ContactableComponent->SetRuntimeContactInfo(
		EProtoContactableType::Creature,
		CreatureName,
		bCanLootCorpse ? GetEnemyCorpseContactActionText(EnemyData) : FText::GetEmpty(),
		FText::GetEmpty(),
		bCanLootCorpse);
}
