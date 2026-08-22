// Sarillo Creative Co.

#include "UI/PlayerMenu/AttributeMenu/ProtoConditionMenu.h"

#include "Characters/Player/Components/ProtoConditionComponent.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"

void UProtoConditionMenu::NativeConstruct()
{
	Super::NativeConstruct();

	if (IsValid(HungerDescriptionText))
	{
		HungerDescriptionText->SetText(HungerDescription);
	}
	if (IsValid(ThirstDescriptionText))
	{
		ThirstDescriptionText->SetText(ThirstDescription);
	}
	if (IsValid(ExhaustionDescriptionText))
	{
		ExhaustionDescriptionText->SetText(ExhaustionDescription);
	}

	RefreshConditionValues();
}

void UProtoConditionMenu::NativeDestruct()
{
	BindConditionComponent(nullptr);
	Super::NativeDestruct();
}

void UProtoConditionMenu::SetConditionComponent(UProtoConditionComponent* NewConditionComponent)
{
	BindConditionComponent(NewConditionComponent);
	RefreshConditionValues();
}

void UProtoConditionMenu::HandleConditionChanged(float Hunger, float Thirst, float Exhaustion)
{
	const float MaxValue = IsValid(ConditionComponent) ? ConditionComponent->GetMaxConditionValue() : 1000.f;
	SetConditionDisplay(HungerBar, HungerValueText, Hunger, MaxValue);
	SetConditionDisplay(ThirstBar, ThirstValueText, Thirst, MaxValue);
	SetConditionDisplay(ExhaustionBar, ExhaustionValueText, Exhaustion, MaxValue);
}

void UProtoConditionMenu::RefreshConditionValues()
{
	if (IsValid(ConditionComponent))
	{
		HandleConditionChanged(
			ConditionComponent->GetHunger(),
			ConditionComponent->GetThirst(),
			ConditionComponent->GetExhaustion());
		return;
	}

	HandleConditionChanged(0.f, 0.f, 0.f);
}

void UProtoConditionMenu::BindConditionComponent(UProtoConditionComponent* NewConditionComponent)
{
	if (ConditionComponent == NewConditionComponent)
	{
		return;
	}

	if (IsValid(ConditionComponent))
	{
		ConditionComponent->OnConditionChanged.RemoveDynamic(this, &ThisClass::HandleConditionChanged);
	}

	ConditionComponent = NewConditionComponent;

	if (IsValid(ConditionComponent))
	{
		ConditionComponent->OnConditionChanged.AddUniqueDynamic(this, &ThisClass::HandleConditionChanged);
	}
}

void UProtoConditionMenu::SetConditionDisplay(UProgressBar* ProgressBar, UTextBlock* ValueText, float Value, float MaxValue) const
{
	const float SafeMaxValue = FMath::Max(1.f, MaxValue);
	const int32 RoundedValue = FMath::RoundToInt(Value);
	const int32 RoundedMaxValue = FMath::RoundToInt(SafeMaxValue);

	if (IsValid(ProgressBar))
	{
		ProgressBar->SetPercent(FMath::Clamp(Value / SafeMaxValue, 0.f, 1.f));
	}

	if (IsValid(ValueText))
	{
		ValueText->SetText(FText::Format(
			NSLOCTEXT("ProtoConditionMenu", "ConditionValueFormat", "{0}/{1}"),
			FText::AsNumber(RoundedValue),
			FText::AsNumber(RoundedMaxValue)));
	}
}
