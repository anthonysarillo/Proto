// Sarillo Creative Co.


#include "ProtoPlayerState.h"

#include "AbilitySystemComponent.h"
#include "Characters/Components/ProtoEquipmentComponent.h"
#include "Characters/Components/ProtoInventoryComponent.h"
#include "Characters/ProtoCharacter.h"
#include "Characters/Player/Components/ProtoActiveEffectComponent.h"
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
#include "GAS/Attributes/ProtoAttributeSet.h"

AProtoPlayerState::AProtoPlayerState()
{
	ProgressionComponent = CreateDefaultSubobject<UProtoProgressionComponent>("ProgressionComponent");
	ConditionComponent = CreateDefaultSubobject<UProtoConditionComponent>("ConditionComponent");
	ActiveEffectComponent = CreateDefaultSubobject<UProtoActiveEffectComponent>("ActiveEffectComponent");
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
		PerkComponent->OnPerksChanged.AddUniqueDynamic(this, &ThisClass::HandlePerksChanged);
	}

	if (IsValid(ActiveEffectComponent))
	{
		ActiveEffectComponent->InitializeActiveEffectDependencies(HumanComponent, TalentComponent);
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

	if (IsValid(HumanComponent))
	{
		HumanComponent->OnHumanAttributesChanged.AddUniqueDynamic(this, &ThisClass::HandleHumanAttributesChanged);
	}

	RefreshPlayerDerivedStats();
}

void AProtoPlayerState::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (IsValid(HumanComponent))
	{
		HumanComponent->OnHumanAttributesChanged.RemoveDynamic(this, &ThisClass::HandleHumanAttributesChanged);
	}

	Super::EndPlay(EndPlayReason);
}

void AProtoPlayerState::ApplyCharacterCreationData(const FProtoCharacterCreationData& CharacterCreationData)
{
	SetPlayerName(CharacterCreationData.CharacterName);

	if (IsValid(TalentComponent))
	{
		TalentComponent->InitializeTalentDependencies(ProgressionComponent, HumanComponent);
	}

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

	RefreshPlayerDerivedStats();
}

void AProtoPlayerState::RefreshPlayerDerivedStats()
{
	if (!IsValid(HumanComponent))
	{
		return;
	}

	AProtoCharacter* ProtoCharacter = Cast<AProtoCharacter>(GetPawn());
	if (!IsValid(ProtoCharacter))
	{
		return;
	}

	const int32 HeartValue = HumanComponent->GetEffectiveValue(EProtoHumanAttribute::Heart);
	const int32 MuscleValue = HumanComponent->GetEffectiveValue(EProtoHumanAttribute::Muscle);
	const int32 NerveValue = HumanComponent->GetEffectiveValue(EProtoHumanAttribute::Nerve);

	if (UAbilitySystemComponent* AbilitySystemComponent = ProtoCharacter->GetAbilitySystemComponent())
	{
		if (const UProtoAttributeSet* AttributeSet = ProtoCharacter->GetAttributeSet())
		{
			const float OldMaxHealth = FMath::Max(0.f, AttributeSet->GetMaxHealth());
			const float OldHealth = FMath::Clamp(AttributeSet->GetHealth(), 0.f, OldMaxHealth);
			const float HealthPercent = OldMaxHealth > 0.f ? OldHealth / OldMaxHealth : 1.f;
			const float NewMaxHealth = FMath::Max(1.f, BaseMaxHealth + static_cast<float>(HeartValue) * MaxHealthPerHeart);
			const float NewHealth = FMath::Clamp(NewMaxHealth * HealthPercent, 0.f, NewMaxHealth);

			AbilitySystemComponent->SetNumericAttributeBase(UProtoAttributeSet::GetMaxHealthAttribute(), NewMaxHealth);
			AbilitySystemComponent->SetNumericAttributeBase(UProtoAttributeSet::GetHealthAttribute(), NewHealth);
			AbilitySystemComponent->SetNumericAttributeBase(
				UProtoAttributeSet::GetCriticalChanceAttribute(),
				FMath::Clamp(static_cast<float>(NerveValue) * CriticalChancePerNerve, 0.f, 1.f));

			AbilitySystemComponent->SetNumericAttributeBase(
				UProtoAttributeSet::GetUnarmedDamageAttribute(),
				FMath::Max(0.f, static_cast<float>(MuscleValue) * UnarmedDamagePerMuscle));
			AbilitySystemComponent->SetNumericAttributeBase(
				UProtoAttributeSet::GetMeleeDamageAttribute(),
				FMath::Max(0.f, static_cast<float>(HeartValue) * MeleeDamagePerHeart));

			float ArmorDamageResistance = 0.f;
			float ArmorDamageThreshold = 0.f;
			if (const UProtoEquipmentComponent* EquipmentComponent = ProtoCharacter->GetEquipmentComponent())
			{
				EquipmentComponent->GetEquippedArmorDefenseStats(ArmorDamageResistance, ArmorDamageThreshold);
			}

			const float PerkDamageThreshold = IsValid(PerkComponent) ? PerkComponent->GetDamageThresholdGranted() : 0.f;
			AbilitySystemComponent->SetNumericAttributeBase(
				UProtoAttributeSet::GetDamageResistanceAttribute(),
				FMath::Clamp(ArmorDamageResistance, 0.f, 0.8f));
			AbilitySystemComponent->SetNumericAttributeBase(
				UProtoAttributeSet::GetDamageThresholdAttribute(),
				FMath::Max(0.f, ArmorDamageThreshold + PerkDamageThreshold));
		}
	}

	if (UProtoInventoryComponent* InventoryComponent = ProtoCharacter->GetInventoryComponent())
	{
		const float PerkBackpackMax = IsValid(PerkComponent) ? PerkComponent->GetBackpackMaxGranted() : 0.f;
		InventoryComponent->SetBackpackMax(FMath::Max(0.f, BaseBackpackMax + static_cast<float>(MuscleValue) * BackpackMaxPerMuscle + PerkBackpackMax));
	}
}

void AProtoPlayerState::HandleHumanAttributesChanged()
{
	RefreshPlayerDerivedStats();
}

void AProtoPlayerState::HandlePerksChanged()
{
	RefreshPlayerDerivedStats();
}
