// Sarillo Creative Co.

#include "Characters/Creature/ProtoCreature.h"

#include "Characters/Components/ProtoBehaviorComponent.h"
#include "Characters/Components/ProtoInventoryComponent.h"
#include "Contact/ProtoContactableComponent.h"
#include "Contact/ProtoContactableData.h"
#include "Contact/ProtoContactTypes.h"
#include "Components/CapsuleComponent.h"
#include "Data/World/ProtoEnemyData.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Characters/NonPlayer/Core/ProtoNonPlayerController.h"

AProtoCreature::AProtoCreature()
{
	PrimaryActorTick.bCanEverTick = false;

	GetCharacterMovement()->GetNavMovementProperties()->bUseAccelerationForPaths = true;
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	GetMesh()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	ContactableComponent = CreateDefaultSubobject<UProtoContactableComponent>("ContactableComponent");
}

void AProtoCreature::BeginPlay()
{
	Super::BeginPlay();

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

	AddDeathCurrencyLoot(EnemyData);

	if (IsValid(ContactableComponent))
	{
		RefreshDeadContactState();
	}

	AwardKillExperience(DeathInstigator, EnemyData);
	ReportKillChallengeCredit(DeathInstigator, EnemyData, EProtoEnemyType::Creature);
	RecordPlayerEnemyEvent(DeathInstigator, IsValid(EnemyData) ? EnemyData->EventToRecordWhenKilledByPlayer.Get() : nullptr);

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

void AProtoCreature::RefreshDeadContactState()
{
	if (!IsValid(ContactableComponent))
	{
		return;
	}

	const bool bHasLoot = IsValid(GetInventoryComponent()) && GetInventoryComponent()->HasLoot();
	const FText CreatureName = IsValid(EnemyData) && !EnemyData->DisplayName.IsEmpty()
		? EnemyData->DisplayName
		: ContactableComponent->GetDisplayName();
	ContactableComponent->SetRuntimeContactInfo(
		EProtoContactableType::Creature,
		CreatureName,
		bHasLoot ? NSLOCTEXT("ProtoCreature", "LootDeadCreatureAction", "E) Loot") : FText::GetEmpty(),
		FText::GetEmpty(),
		bHasLoot);
}
