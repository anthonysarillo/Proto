// Sarillo Creative Co.

#include "Characters/Components/ProtoBehaviorComponent.h"

UProtoBehaviorComponent::UProtoBehaviorComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UProtoBehaviorComponent::SetBehaviorData(UProtoBehaviorData* NewBehaviorData)
{
	BehaviorData = NewBehaviorData;

	UE_LOG(LogTemp, Log, TEXT("Behavior component on %s set behavior data to %s."),
		*GetNameSafe(GetOwner()),
		*GetNameSafe(BehaviorData));
}

EProtoActorRole UProtoBehaviorComponent::GetRole() const
{
	return IsValid(BehaviorData) ? BehaviorData->Role : EProtoActorRole::None;
}

EProtoAggression UProtoBehaviorComponent::GetAggression() const
{
	return IsValid(BehaviorData) ? BehaviorData->Aggression : EProtoAggression::Unaggressive;
}

EProtoConfidence UProtoBehaviorComponent::GetConfidence() const
{
	return IsValid(BehaviorData) ? BehaviorData->Confidence : EProtoConfidence::Average;
}

EProtoAssistance UProtoBehaviorComponent::GetAssistance() const
{
	return IsValid(BehaviorData) ? BehaviorData->Assistance : EProtoAssistance::HelpsNobody;
}

bool UProtoBehaviorComponent::IsAggressive() const
{
	return GetAggression() != EProtoAggression::Unaggressive;
}

bool UProtoBehaviorComponent::IsVeryAggressiveOrWorse() const
{
	const EProtoAggression CurrentAggression = GetAggression();
	return CurrentAggression == EProtoAggression::VeryAggressive || CurrentAggression == EProtoAggression::Frenzied;
}

bool UProtoBehaviorComponent::IsFrenzied() const
{
	return GetAggression() == EProtoAggression::Frenzied;
}

bool UProtoBehaviorComponent::CanFlee() const
{
	return IsValid(BehaviorData) && BehaviorData->bCanFlee && GetConfidence() != EProtoConfidence::Foolhardy;
}

bool UProtoBehaviorComponent::CanWarn() const
{
	return IsValid(BehaviorData) && BehaviorData->bCanWarn && BehaviorData->WarningDistance > 0.f;
}

bool UProtoBehaviorComponent::HelpsNobody() const
{
	return GetAssistance() == EProtoAssistance::HelpsNobody;
}

bool UProtoBehaviorComponent::HelpsAllies() const
{
	return GetAssistance() == EProtoAssistance::HelpsAllies;
}

bool UProtoBehaviorComponent::HelpsFriendsAndAllies() const
{
	return GetAssistance() == EProtoAssistance::HelpsFriendsAndAllies;
}

float UProtoBehaviorComponent::GetDetectionRadius() const
{
	return IsValid(BehaviorData) ? BehaviorData->DetectionRadius : 0.f;
}

float UProtoBehaviorComponent::GetPreferredCombatDistance() const
{
	return IsValid(BehaviorData) ? BehaviorData->PreferredCombatDistance : 0.f;
}

float UProtoBehaviorComponent::GetMinimumCombatDistance() const
{
	return IsValid(BehaviorData) ? BehaviorData->MinimumCombatDistance : 0.f;
}

float UProtoBehaviorComponent::GetMaximumCombatDistance() const
{
	return IsValid(BehaviorData) ? BehaviorData->MaximumCombatDistance : 0.f;
}

float UProtoBehaviorComponent::GetWarningDistance() const
{
	return IsValid(BehaviorData) ? BehaviorData->WarningDistance : 0.f;
}

float UProtoBehaviorComponent::GetAttackRateMultiplier() const
{
	return IsValid(BehaviorData) ? FMath::Max(0.05f, BehaviorData->AttackRateMultiplier) : 0.65f;
}

float UProtoBehaviorComponent::GetRangedAccuracy() const
{
	return IsValid(BehaviorData) ? FMath::Clamp(BehaviorData->RangedAccuracy, 0.f, 1.f) : 0.55f;
}

float UProtoBehaviorComponent::GetMeleeAccuracy() const
{
	return IsValid(BehaviorData) ? FMath::Clamp(BehaviorData->MeleeAccuracy, 0.f, 1.f) : 0.75f;
}
