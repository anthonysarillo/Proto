// Sarillo Creative Co.


#include "ProtoNonPlayer.h"

#include "Characters/Components/ProtoInventoryComponent.h"
#include "Contact/ProtoContactableComponent.h"
#include "Contact/ProtoContactTypes.h"
#include "Conversation/ProtoConversationComponent.h"
#include "GameFramework/CharacterMovementComponent.h"


AProtoNonPlayer::AProtoNonPlayer()
{
	PrimaryActorTick.bCanEverTick = false;
	
	GetCharacterMovement()->GetNavMovementProperties()->bUseAccelerationForPaths = true;
	
	GetMesh()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	ContactableComponent = CreateDefaultSubobject<UProtoContactableComponent>("ContactableComponent");
	ConversationComponent = CreateDefaultSubobject<UProtoConversationComponent>("ConversationComponent");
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

	AddDeathCurrencyLoot(EnemyData);

	if (IsValid(ContactableComponent))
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
	ReportKillChallengeCredit(DeathInstigator, EnemyData, EProtoEnemyType::NonPlayer);

	K2_OnNonPlayerDied(DeathInstigator);

	UE_LOG(LogTemp, Log, TEXT("ProtoNonPlayer %s death behavior finished. HasLoot=%s."),
		*GetNameSafe(this),
		IsValid(GetInventoryComponent()) && GetInventoryComponent()->HasLoot() ? TEXT("true") : TEXT("false"));
}

