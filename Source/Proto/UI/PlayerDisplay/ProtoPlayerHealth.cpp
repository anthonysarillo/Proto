// Sarillo Creative Co.

#include "UI/PlayerDisplay/ProtoPlayerHealth.h"

#include "AbilitySystemComponent.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Components/ProgressBar.h"
#include "GAS/Attributes/ProtoAttributeSet.h"

void UProtoPlayerHealth::NativeConstruct()
{
	Super::NativeConstruct();
	RefreshPlayerHealth();
}

void UProtoPlayerHealth::NativeDestruct()
{
	UnbindHealthDelegates();
	Super::NativeDestruct();
}

void UProtoPlayerHealth::SetOwningProtoPlayer(AProtoPlayer* NewOwningProtoPlayer)
{
	if (OwningProtoPlayer == NewOwningProtoPlayer)
	{
		RefreshPlayerHealth();
		return;
	}

	UnbindHealthDelegates();
	OwningProtoPlayer = NewOwningProtoPlayer;
	BindHealthDelegates();
	RefreshPlayerHealth();
}

void UProtoPlayerHealth::RefreshPlayerHealth()
{
	if (!IsValid(PlayerHealthBar))
	{
		return;
	}

	const UProtoAttributeSet* AttributeSet = IsValid(OwningProtoPlayer)
		? OwningProtoPlayer->GetAttributeSet()
		: nullptr;
	if (!IsValid(AttributeSet))
	{
		PlayerHealthBar->SetPercent(0.f);
		return;
	}

	const float MaxHealth = FMath::Max(0.f, AttributeSet->GetMaxHealth());
	const float HealthPercent = MaxHealth > 0.f
		? FMath::Clamp(AttributeSet->GetHealth() / MaxHealth, 0.f, 1.f)
		: 0.f;
	PlayerHealthBar->SetPercent(HealthPercent);
}

void UProtoPlayerHealth::BindHealthDelegates()
{
	UAbilitySystemComponent* AbilitySystemComponent = IsValid(OwningProtoPlayer)
		? OwningProtoPlayer->GetAbilitySystemComponent()
		: nullptr;
	if (!IsValid(AbilitySystemComponent))
	{
		return;
	}

	BoundAbilitySystemComponent = AbilitySystemComponent;
	HealthChangedHandle = AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(UProtoAttributeSet::GetHealthAttribute())
		.AddUObject(this, &ThisClass::HandleHealthChanged);
	MaxHealthChangedHandle = AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(UProtoAttributeSet::GetMaxHealthAttribute())
		.AddUObject(this, &ThisClass::HandleHealthChanged);
}

void UProtoPlayerHealth::UnbindHealthDelegates()
{
	UAbilitySystemComponent* AbilitySystemComponent = BoundAbilitySystemComponent.Get();
	if (IsValid(AbilitySystemComponent))
	{
		if (HealthChangedHandle.IsValid())
		{
			AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(UProtoAttributeSet::GetHealthAttribute()).Remove(HealthChangedHandle);
		}

		if (MaxHealthChangedHandle.IsValid())
		{
			AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(UProtoAttributeSet::GetMaxHealthAttribute()).Remove(MaxHealthChangedHandle);
		}
	}

	HealthChangedHandle.Reset();
	MaxHealthChangedHandle.Reset();
	BoundAbilitySystemComponent.Reset();
}

void UProtoPlayerHealth::HandleHealthChanged(const FOnAttributeChangeData& ChangeData)
{
	RefreshPlayerHealth();
}
