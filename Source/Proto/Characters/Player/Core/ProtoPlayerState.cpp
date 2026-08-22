// Sarillo Creative Co.


#include "ProtoPlayerState.h"

#include "Characters/Player/Components/ProtoChallengeComponent.h"
#include "Characters/Player/Components/ProtoConditionComponent.h"
#include "Characters/Player/Components/ProtoEventComponent.h"
#include "Characters/Player/Components/ProtoHumanComponent.h"
#include "Characters/Player/Components/ProtoHonorComponent.h"
#include "Characters/Player/Components/ProtoPerkComponent.h"
#include "Characters/Player/Components/ProtoProgressionComponent.h"
#include "Characters/Player/Components/ProtoRespectComponent.h"
#include "Characters/Player/Components/ProtoTalentComponent.h"

AProtoPlayerState::AProtoPlayerState()
{
	ProgressionComponent = CreateDefaultSubobject<UProtoProgressionComponent>("ProgressionComponent");
	ConditionComponent = CreateDefaultSubobject<UProtoConditionComponent>("ConditionComponent");
	HumanComponent = CreateDefaultSubobject<UProtoHumanComponent>("HumanComponent");
	TalentComponent = CreateDefaultSubobject<UProtoTalentComponent>("TalentComponent");
	PerkComponent = CreateDefaultSubobject<UProtoPerkComponent>("PerkComponent");
	ChallengeComponent = CreateDefaultSubobject<UProtoChallengeComponent>("ChallengeComponent");
	HonorComponent = CreateDefaultSubobject<UProtoHonorComponent>("HonorComponent");
	RespectComponent = CreateDefaultSubobject<UProtoRespectComponent>("RespectComponent");
	EventComponent = CreateDefaultSubobject<UProtoEventComponent>("EventComponent");
}

void AProtoPlayerState::BeginPlay()
{
	Super::BeginPlay();

	if (IsValid(TalentComponent))
	{
		TalentComponent->InitializeTalentDependencies(ProgressionComponent, HumanComponent);
	}

	if (IsValid(PerkComponent))
	{
		PerkComponent->InitializePerkDependencies(ProgressionComponent, HumanComponent, TalentComponent);
	}

	if (IsValid(ChallengeComponent))
	{
		ChallengeComponent->InitializeChallengeDependencies(ProgressionComponent, PerkComponent);
	}

	if (IsValid(EventComponent))
	{
		EventComponent->InitializeEventDependencies(HonorComponent, RespectComponent, ProgressionComponent, PerkComponent, ChallengeComponent);
	}
}
