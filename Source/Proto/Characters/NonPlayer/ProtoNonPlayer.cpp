// Sarillo Creative Co.


#include "ProtoNonPlayer.h"

#include "Characters/Components/ProtoInventoryComponent.h"
#include "Characters/Player/Components/ProtoAppearanceComponent.h"
#include "Contact/ProtoContactableComponent.h"
#include "Contact/ProtoContactTypes.h"
#include "Conversation/ProtoConversationComponent.h"
#include "Conversation/ProtoConversationData.h"
#include "Data/Appearance/ProtoAppearanceData.h"
#include "Data/World/ProtoEnemyData.h"
#include "Data/World/ProtoNonPlayerData.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "World/Vendors/ProtoVendorComponent.h"


AProtoNonPlayer::AProtoNonPlayer()
{
	PrimaryActorTick.bCanEverTick = false;
	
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

