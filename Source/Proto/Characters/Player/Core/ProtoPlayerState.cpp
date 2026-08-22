// Sarillo Creative Co.


#include "ProtoPlayerState.h"

#include "Characters/Player/Components/ProtoConditionComponent.h"
#include "Characters/Player/Components/ProtoHumanComponent.h"
#include "Characters/Player/Components/ProtoPerkComponent.h"
#include "Characters/Player/Components/ProtoProgressionComponent.h"
#include "Characters/Player/Components/ProtoTalentComponent.h"

AProtoPlayerState::AProtoPlayerState()
{
	ProgressionComponent = CreateDefaultSubobject<UProtoProgressionComponent>("ProgressionComponent");
	ConditionComponent = CreateDefaultSubobject<UProtoConditionComponent>("ConditionComponent");
	HumanComponent = CreateDefaultSubobject<UProtoHumanComponent>("HumanComponent");
	TalentComponent = CreateDefaultSubobject<UProtoTalentComponent>("TalentComponent");
	PerkComponent = CreateDefaultSubobject<UProtoPerkComponent>("PerkComponent");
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
}
