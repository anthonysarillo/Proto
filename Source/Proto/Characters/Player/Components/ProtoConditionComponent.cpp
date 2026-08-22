// Sarillo Creative Co.

#include "Characters/Player/Components/ProtoConditionComponent.h"

UProtoConditionComponent::UProtoConditionComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UProtoConditionComponent::BeginPlay()
{
	Super::BeginPlay();
	ClampValues();
	BroadcastConditionChanged();
}

void UProtoConditionComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (DeltaTime <= 0.f)
	{
		return;
	}

	const float OldHunger = Hunger;
	const float OldThirst = Thirst;
	const float OldExhaustion = Exhaustion;

	Hunger += HungerPerSecond * DeltaTime;
	Thirst += ThirstPerSecond * DeltaTime;
	Exhaustion += ExhaustionPerSecond * DeltaTime;
	ClampValues();

	if (!FMath::IsNearlyEqual(OldHunger, Hunger)
		|| !FMath::IsNearlyEqual(OldThirst, Thirst)
		|| !FMath::IsNearlyEqual(OldExhaustion, Exhaustion))
	{
		BroadcastConditionChanged();
	}
}

void UProtoConditionComponent::AddHunger(float Amount)
{
	Hunger += Amount;
	ClampValues();
	BroadcastConditionChanged();
}

void UProtoConditionComponent::AddThirst(float Amount)
{
	Thirst += Amount;
	ClampValues();
	BroadcastConditionChanged();
}

void UProtoConditionComponent::AddExhaustion(float Amount)
{
	Exhaustion += Amount;
	ClampValues();
	BroadcastConditionChanged();
}

void UProtoConditionComponent::SetConditionValues(float NewHunger, float NewThirst, float NewExhaustion)
{
	Hunger = NewHunger;
	Thirst = NewThirst;
	Exhaustion = NewExhaustion;
	ClampValues();
	BroadcastConditionChanged();
}

FProtoSavedConditionState UProtoConditionComponent::MakeSaveData() const
{
	FProtoSavedConditionState SaveData;
	SaveData.Hunger = Hunger;
	SaveData.Thirst = Thirst;
	SaveData.Exhaustion = Exhaustion;
	return SaveData;
}

void UProtoConditionComponent::ApplySaveData(const FProtoSavedConditionState& SaveData)
{
	SetConditionValues(SaveData.Hunger, SaveData.Thirst, SaveData.Exhaustion);
}

void UProtoConditionComponent::ClampValues()
{
	MaxConditionValue = FMath::Max(1.f, MaxConditionValue);
	Hunger = FMath::Clamp(Hunger, 0.f, MaxConditionValue);
	Thirst = FMath::Clamp(Thirst, 0.f, MaxConditionValue);
	Exhaustion = FMath::Clamp(Exhaustion, 0.f, MaxConditionValue);
}

void UProtoConditionComponent::BroadcastConditionChanged()
{
	OnConditionChanged.Broadcast(Hunger, Thirst, Exhaustion);
}
