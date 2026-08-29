// Sarillo Creative Co.

#include "Characters/Player/Components/ProtoConditionComponent.h"

#include "AbilitySystemComponent.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Characters/Player/Core/ProtoPlayerController.h"
#include "GAS/Attributes/ProtoAttributeSet.h"
#include "GameFramework/PlayerState.h"
#include "TimerManager.h"

UProtoConditionComponent::UProtoConditionComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UProtoConditionComponent::BeginPlay()
{
	Super::BeginPlay();
	ClampValues();
	BroadcastConditionChanged();
	EvaluateConditionConsequences();

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimer(
			ConditionTickTimerHandle,
			this,
			&ThisClass::HandleConditionTick,
			FMath::Max(0.05f, ConditionTickInterval),
			true);
	}
}

void UProtoConditionComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(ConditionTickTimerHandle);
	}

	Super::EndPlay(EndPlayReason);
}

void UProtoConditionComponent::HandleConditionTick()
{
	const float DeltaTime = FMath::Max(0.05f, ConditionTickInterval);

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
		EvaluateConditionConsequences();
	}
}

float UProtoConditionComponent::GetMovementSpeedMultiplier() const
{
	if (MaxConditionValue <= 0.f || Exhaustion <= ExhaustionMovementPenaltyThreshold)
	{
		return 1.f;
	}

	const float PenaltyAlpha = FMath::Clamp(
		(Exhaustion - ExhaustionMovementPenaltyThreshold) / FMath::Max(1.f, MaxConditionValue - ExhaustionMovementPenaltyThreshold),
		0.f,
		1.f);
	return FMath::Lerp(1.f, ExhaustionMinimumMovementMultiplier, PenaltyAlpha);
}

void UProtoConditionComponent::AddHunger(float Amount)
{
	Hunger += Amount;
	ClampValues();
	BroadcastConditionChanged();
	EvaluateConditionConsequences();
}

void UProtoConditionComponent::AddThirst(float Amount)
{
	Thirst += Amount;
	ClampValues();
	BroadcastConditionChanged();
	EvaluateConditionConsequences();
}

void UProtoConditionComponent::AddExhaustion(float Amount)
{
	Exhaustion += Amount;
	ClampValues();
	BroadcastConditionChanged();
	EvaluateConditionConsequences();
}

void UProtoConditionComponent::SetConditionValues(float NewHunger, float NewThirst, float NewExhaustion)
{
	Hunger = NewHunger;
	Thirst = NewThirst;
	Exhaustion = NewExhaustion;
	ClampValues();
	BroadcastConditionChanged();
	EvaluateConditionConsequences();
}

void UProtoConditionComponent::AdvanceTimeHours(float Hours, bool bSleeping)
{
	const float ClampedHours = FMath::Max(0.f, Hours);
	if (ClampedHours <= 0.f)
	{
		return;
	}

	if (bSleeping)
	{
		Hunger += HungerPerSleepHour * ClampedHours;
		Thirst += ThirstPerSleepHour * ClampedHours;

		if (FullRestHours > 0.f && ClampedHours >= FullRestHours)
		{
			Exhaustion = 0.f;
		}
		else
		{
			Exhaustion -= ExhaustionRecoveryPerSleepHour * ClampedHours;
		}
	}
	else
	{
		Hunger += HungerPerWaitHour * ClampedHours;
		Thirst += ThirstPerWaitHour * ClampedHours;
		Exhaustion += ExhaustionPerWaitHour * ClampedHours;
	}

	ClampValues();
	BroadcastConditionChanged();
	EvaluateConditionConsequences();

	UE_LOG(LogTemp, Log, TEXT("Condition advanced %.2f hour(s). Sleeping=%s Hunger=%.2f Thirst=%.2f Exhaustion=%.2f."),
		ClampedHours,
		bSleeping ? TEXT("true") : TEXT("false"),
		Hunger,
		Thirst,
		Exhaustion);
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
	NotifyPlayerConditionMovementChanged();
}

void UProtoConditionComponent::EvaluateConditionConsequences()
{
	const float CurrentTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f;

	if (Hunger >= CriticalThreshold && CanQueuePopup(LastHungerPopupTime))
	{
		LastHungerPopupTime = CurrentTime;
		QueueConditionGameplayMessage(NSLOCTEXT("ProtoCondition", "HungerCritical", "You are starving."));
	}
	else if (Hunger >= WarningThreshold && CanQueuePopup(LastHungerPopupTime))
	{
		LastHungerPopupTime = CurrentTime;
		QueueConditionGameplayMessage(NSLOCTEXT("ProtoCondition", "HungerWarning", "You are hungry."));
	}

	if (Thirst >= CriticalThreshold && CanQueuePopup(LastThirstPopupTime))
	{
		LastThirstPopupTime = CurrentTime;
		QueueConditionGameplayMessage(NSLOCTEXT("ProtoCondition", "ThirstCritical", "You are dehydrated."));
	}
	else if (Thirst >= WarningThreshold && CanQueuePopup(LastThirstPopupTime))
	{
		LastThirstPopupTime = CurrentTime;
		QueueConditionGameplayMessage(NSLOCTEXT("ProtoCondition", "ThirstWarning", "You are thirsty."));
	}

	if (Exhaustion >= CriticalThreshold && CanQueuePopup(LastExhaustionPopupTime))
	{
		LastExhaustionPopupTime = CurrentTime;
		QueueConditionGameplayMessage(NSLOCTEXT("ProtoCondition", "ExhaustionCritical", "You are exhausted."));
	}
	else if (Exhaustion >= WarningThreshold && CanQueuePopup(LastExhaustionPopupTime))
	{
		LastExhaustionPopupTime = CurrentTime;
		QueueConditionGameplayMessage(NSLOCTEXT("ProtoCondition", "ExhaustionWarning", "You are tired."));
	}

	ApplyConditionHealthDamage();
}

void UProtoConditionComponent::ApplyConditionHealthDamage()
{
	if (HealthDamagePerTick <= 0.f)
	{
		return;
	}

	const float CurrentTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f;
	if (CurrentTime - LastHealthDamageTime < HealthDamageInterval)
	{
		return;
	}

	float DamageToApply = 0.f;
	if (Hunger >= HealthDamageThreshold)
	{
		DamageToApply += HealthDamagePerTick;
	}
	if (Thirst >= HealthDamageThreshold)
	{
		DamageToApply += HealthDamagePerTick;
	}

	if (DamageToApply <= 0.f)
	{
		return;
	}

	const APlayerState* OwningPlayerState = Cast<APlayerState>(GetOwner());
	AProtoPlayer* ProtoPlayer = IsValid(OwningPlayerState) ? Cast<AProtoPlayer>(OwningPlayerState->GetPawn()) : nullptr;
	if (!IsValid(ProtoPlayer) || ProtoPlayer->IsDead())
	{
		return;
	}

	UAbilitySystemComponent* AbilitySystemComponent = ProtoPlayer->GetAbilitySystemComponent();
	const UProtoAttributeSet* AttributeSet = ProtoPlayer->GetAttributeSet();
	if (!IsValid(AbilitySystemComponent) || !IsValid(AttributeSet))
	{
		return;
	}

	LastHealthDamageTime = CurrentTime;
	const float NewHealth = FMath::Clamp(AttributeSet->GetHealth() - DamageToApply, 0.f, AttributeSet->GetMaxHealth());
	AbilitySystemComponent->SetNumericAttributeBase(UProtoAttributeSet::GetHealthAttribute(), NewHealth);

	UE_LOG(LogTemp, Log, TEXT("Condition damage applied: %.2f. Hunger=%.2f Thirst=%.2f Exhaustion=%.2f."),
		DamageToApply,
		Hunger,
		Thirst,
		Exhaustion);
}

void UProtoConditionComponent::NotifyPlayerConditionMovementChanged() const
{
	const APlayerState* OwningPlayerState = Cast<APlayerState>(GetOwner());
	AProtoPlayer* ProtoPlayer = IsValid(OwningPlayerState) ? Cast<AProtoPlayer>(OwningPlayerState->GetPawn()) : nullptr;
	if (IsValid(ProtoPlayer))
	{
		ProtoPlayer->HandleConditionChanged(GetMovementSpeedMultiplier());
	}
}

void UProtoConditionComponent::QueueConditionGameplayMessage(const FText& Message) const
{
	const APlayerState* OwningPlayerState = Cast<APlayerState>(GetOwner());
	AProtoPlayerController* ProtoPlayerController = IsValid(OwningPlayerState)
		? Cast<AProtoPlayerController>(OwningPlayerState->GetPlayerController())
		: nullptr;
	if (IsValid(ProtoPlayerController))
	{
		ProtoPlayerController->QueueGameplayPopupMessage(Message);
	}
}

bool UProtoConditionComponent::CanQueuePopup(float LastPopupTime) const
{
	const float CurrentTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f;
	return CurrentTime - LastPopupTime >= PopupCooldown;
}
