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
#include "Characters/Player/Components/ProtoTribeComponent.h"
#include "Data/Attributes/ProtoTalentData.h"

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
	TribeComponent = CreateDefaultSubobject<UProtoTribeComponent>("TribeComponent");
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

	if (IsValid(TribeComponent))
	{
		TribeComponent->InitializeTribeDependencies(HonorComponent, RespectComponent);
	}
}

void AProtoPlayerState::ApplyCharacterCreationData(const FProtoCharacterCreationData& CharacterCreationData)
{
	SetPlayerName(CharacterCreationData.CharacterName);

	if (IsValid(HumanComponent))
	{
		HumanComponent->ApplySaveData(CharacterCreationData.HumanState);
	}

	if (IsValid(TalentComponent))
	{
		TArray<UProtoTalentData*> TagTalents;
		for (const TSoftObjectPtr<UProtoTalentData>& TaggedTalent : CharacterCreationData.TaggedTalents)
		{
			UProtoTalentData* TalentData = TaggedTalent.LoadSynchronous();
			if (IsValid(TalentData))
			{
				TagTalents.Add(TalentData);
			}
		}

		TalentComponent->ApplyCharacterCreationTagTalents(TagTalents);
	}
}
