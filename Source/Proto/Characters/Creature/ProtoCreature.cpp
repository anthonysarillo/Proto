// Sarillo Creative Co.

#include "Characters/Creature/ProtoCreature.h"

#include "Characters/Components/ProtoInventoryComponent.h"
#include "Contact/ProtoContactableComponent.h"
#include "Contact/ProtoContactableData.h"
#include "Contact/ProtoContactTypes.h"
#include "Data/World/ProtoEnemyData.h"
#include "GameFramework/CharacterMovementComponent.h"

AProtoCreature::AProtoCreature()
{
	PrimaryActorTick.bCanEverTick = false;

	GetCharacterMovement()->GetNavMovementProperties()->bUseAccelerationForPaths = true;
	GetMesh()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	ContactableComponent = CreateDefaultSubobject<UProtoContactableComponent>("ContactableComponent");
}

void AProtoCreature::BeginPlay()
{
	Super::BeginPlay();

	if (!bAllowContact && IsValid(ContactableComponent))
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
	else if (bAllowContact && IsValid(ContactableComponent) && !IsValid(ContactableComponent->GetContactableData()))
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

	if (bDisableContactOnDeath && IsValid(ContactableComponent))
	{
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

	AwardKillExperience(DeathInstigator, EnemyData);
	AwardKillCurrency(DeathInstigator, EnemyData);
	ReportKillChallengeCredit(DeathInstigator, EnemyData, EProtoEnemyType::Creature);

	K2_OnCreatureDied(DeathInstigator);

	UE_LOG(LogTemp, Log, TEXT("ProtoCreature %s death behavior finished. ContactDisabled=%s."),
		*GetNameSafe(this),
		bDisableContactOnDeath ? TEXT("true") : TEXT("false"));
}
