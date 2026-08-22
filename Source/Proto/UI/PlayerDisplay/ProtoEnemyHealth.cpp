// Sarillo Creative Co.

#include "UI/PlayerDisplay/ProtoEnemyHealth.h"

#include "AbilitySystemComponent.h"
#include "Characters/ProtoCharacter.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Contact/ProtoContactableComponent.h"
#include "GAS/Attributes/ProtoAttributeSet.h"

void UProtoEnemyHealth::NativeConstruct()
{
	Super::NativeConstruct();
	RefreshEnemyHealth();
}

void UProtoEnemyHealth::NativeDestruct()
{
	UnbindHealthDelegates();
	Super::NativeDestruct();
}

void UProtoEnemyHealth::SetEnemyCharacter(AProtoCharacter* NewEnemyCharacter)
{
	if (EnemyCharacter == NewEnemyCharacter)
	{
		RefreshEnemyHealth();
		return;
	}

	UnbindHealthDelegates();
	EnemyCharacter = NewEnemyCharacter;
	BindHealthDelegates();
	RefreshEnemyHealth();
}

void UProtoEnemyHealth::ClearEnemyCharacter()
{
	UnbindHealthDelegates();
	EnemyCharacter = nullptr;
	RefreshEnemyHealth();
}

void UProtoEnemyHealth::RefreshEnemyHealth()
{
	const UProtoAttributeSet* AttributeSet = IsValid(EnemyCharacter)
		? EnemyCharacter->GetAttributeSet()
		: nullptr;

	if (IsValid(EnemyNameText))
	{
		EnemyNameText->SetText(IsValid(EnemyCharacter) ? GetEnemyDisplayName() : FText::GetEmpty());
	}

	if (!IsValid(EnemyHealthBar))
	{
		return;
	}

	if (!IsValid(AttributeSet))
	{
		EnemyHealthBar->SetPercent(0.f);
		return;
	}

	const float MaxHealth = FMath::Max(0.f, AttributeSet->GetMaxHealth());
	const float HealthPercent = MaxHealth > 0.f
		? FMath::Clamp(AttributeSet->GetHealth() / MaxHealth, 0.f, 1.f)
		: 0.f;
	EnemyHealthBar->SetPercent(HealthPercent);
}

void UProtoEnemyHealth::BindHealthDelegates()
{
	UAbilitySystemComponent* AbilitySystemComponent = IsValid(EnemyCharacter)
		? EnemyCharacter->GetAbilitySystemComponent()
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

void UProtoEnemyHealth::UnbindHealthDelegates()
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

void UProtoEnemyHealth::HandleHealthChanged(const FOnAttributeChangeData& ChangeData)
{
	RefreshEnemyHealth();
}

FText UProtoEnemyHealth::GetEnemyDisplayName() const
{
	if (!IsValid(EnemyCharacter))
	{
		return FText::GetEmpty();
	}

	if (const UProtoContactableComponent* ContactableComponent = EnemyCharacter->FindComponentByClass<UProtoContactableComponent>())
	{
		if (!ContactableComponent->GetDisplayName().IsEmpty())
		{
			return ContactableComponent->GetDisplayName();
		}
	}

	return FText::FromString(EnemyCharacter->GetName());
}
