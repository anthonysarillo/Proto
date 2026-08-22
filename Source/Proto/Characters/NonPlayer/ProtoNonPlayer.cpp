// Sarillo Creative Co.


#include "ProtoNonPlayer.h"

#include "Characters/Player/Components/ProtoChallengeComponent.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Contact/ProtoContactableComponent.h"
#include "Contact/ProtoContactTypes.h"
#include "Data/World/ProtoEnemyData.h"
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
		ContactableComponent->SetRuntimeContactInfo(
			EProtoContactableType::NonPlayer,
			ContactableComponent->GetDisplayName(),
			FText::GetEmpty(),
			FText::GetEmpty(),
			false);
	}

	if (AProtoCharacter* KillingCharacter = Cast<AProtoCharacter>(DeathInstigator))
	{
		if (AProtoPlayerState* ProtoPlayerState = KillingCharacter->GetPlayerState<AProtoPlayerState>())
		{
			if (UProtoChallengeComponent* ChallengeComponent = ProtoPlayerState->GetChallengeComponent())
			{
				const EProtoEnemyType EnemyType = IsValid(EnemyData) ? EnemyData->EnemyType : EProtoEnemyType::NonPlayer;
				const FName SpecificEnemyId = IsValid(EnemyData) ? EnemyData->EnemyId : NAME_None;
				ChallengeComponent->ReportKill(EnemyType, SpecificEnemyId, GetLastDamageWeaponData());
			}
		}
	}

	K2_OnNonPlayerDied(DeathInstigator);

	UE_LOG(LogTemp, Log, TEXT("ProtoNonPlayer %s death behavior finished. ContactDisabled=%s."),
		*GetNameSafe(this),
		bDisableContactOnDeath ? TEXT("true") : TEXT("false"));
}

