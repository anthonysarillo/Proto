// Sarillo Creative Co.


#include "ProtoNonPlayer.h"

#include "Characters/Components/ProtoInventoryComponent.h"
#include "Contact/ProtoContactableComponent.h"
#include "Contact/ProtoContactTypes.h"
#include "GameFramework/CharacterMovementComponent.h"


AProtoNonPlayer::AProtoNonPlayer()
{
	PrimaryActorTick.bCanEverTick = false;
	
	GetCharacterMovement()->GetNavMovementProperties()->bUseAccelerationForPaths = true;
	
	GetMesh()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	ContactableComponent = CreateDefaultSubobject<UProtoContactableComponent>("ContactableComponent");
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

	if (bDisableContactOnDeath && IsValid(ContactableComponent))
	{
		const bool bHasLoot = IsValid(GetInventoryComponent()) && GetInventoryComponent()->HasLoot();
		ContactableComponent->SetRuntimeContactInfo(
			EProtoContactableType::NonPlayer,
			ContactableComponent->GetDisplayName(),
			bHasLoot ? NSLOCTEXT("ProtoNonPlayer", "LootDeadNonPlayerAction", "E) Loot") : FText::GetEmpty(),
			FText::GetEmpty(),
			bHasLoot);
	}

	AwardKillExperience(DeathInstigator, EnemyData);
	AwardKillCurrency(DeathInstigator, EnemyData);
	ReportKillChallengeCredit(DeathInstigator, EnemyData, EProtoEnemyType::NonPlayer);

	K2_OnNonPlayerDied(DeathInstigator);

	UE_LOG(LogTemp, Log, TEXT("ProtoNonPlayer %s death behavior finished. ContactDisabled=%s."),
		*GetNameSafe(this),
		bDisableContactOnDeath ? TEXT("true") : TEXT("false"));
}

