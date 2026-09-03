// Sarillo Creative Co.

#include "UI/PlayerMenu/AttributeMenu/ProtoConditionMenu.h"

#include "AbilitySystemComponent.h"
#include "Characters/ProtoCharacter.h"
#include "Characters/Player/Components/ProtoActiveEffectComponent.h"
#include "Characters/Player/Components/ProtoConditionComponent.h"
#include "Characters/Components/ProtoInventoryComponent.h"
#include "Components/Button.h"
#include "Components/ScrollBox.h"
#include "Components/ScrollBoxSlot.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Components/WidgetSwitcher.h"
#include "Data/Items/ProtoProvisionData.h"
#include "GameplayEffect.h"
#include "UI/PlayerMenu/AttributeMenu/ProtoActiveEffectEntry.h"
#include "UI/PlayerMenu/AttributeMenu/ProtoBodyConditionMenu.h"
#include "UI/Popups/ProtoAddictionCurePopup.h"

void UProtoConditionMenu::NativeConstruct()
{
	Super::NativeConstruct();

	if (IsValid(ConditionOverviewButton))
	{
		ConditionOverviewButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleConditionOverviewButtonClicked);
	}

	if (IsValid(BodyButton))
	{
		BodyButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleBodyButtonClicked);
	}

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
	RefreshBodyPartValues();
	RefreshActiveEffects();
	ShowConditionOverviewPage();
}

void UProtoConditionMenu::NativeDestruct()
{
	BindConditionComponent(nullptr);
	BindActiveEffectComponent(nullptr);
	Super::NativeDestruct();
}

void UProtoConditionMenu::SetConditionComponent(UProtoConditionComponent* NewConditionComponent)
{
	BindConditionComponent(NewConditionComponent);
	RefreshConditionValues();
}

void UProtoConditionMenu::SetAbilitySystemComponent(UAbilitySystemComponent* NewAbilitySystemComponent)
{
	if (AbilitySystemComponent == NewAbilitySystemComponent)
	{
		return;
	}

	AbilitySystemComponent = NewAbilitySystemComponent;
	RefreshActiveEffects();
}

void UProtoConditionMenu::SetActiveEffectComponent(UProtoActiveEffectComponent* NewActiveEffectComponent)
{
	BindActiveEffectComponent(NewActiveEffectComponent);
	RefreshActiveEffects();
}

void UProtoConditionMenu::SetInventoryComponent(UProtoInventoryComponent* NewInventoryComponent)
{
	InventoryComponent = NewInventoryComponent;
}

void UProtoConditionMenu::SetObservedCharacter(AProtoCharacter* NewObservedCharacter)
{
	if (ObservedCharacter == NewObservedCharacter)
	{
		return;
	}

	ObservedCharacter = NewObservedCharacter;
	RefreshBodyPartValues();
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

void UProtoConditionMenu::RefreshBodyPartValues()
{
	if (IsValid(BodyConditionMenu))
	{
		BodyConditionMenu->SetObservedCharacter(ObservedCharacter);
		BodyConditionMenu->RefreshBodyPartValues();
	}
}

void UProtoConditionMenu::RefreshActiveEffects()
{
	if (!IsValid(ActiveEffectsScrollBox))
	{
		return;
	}

	ActiveEffectsScrollBox->ClearChildren();

	if (!ActiveEffectEntryClass)
	{
		return;
	}

	if (IsValid(ActiveEffectComponent))
	{
		for (const FProtoActiveEffect& ActiveEffect : ActiveEffectComponent->GetActiveEffects())
		{
			UProtoActiveEffectEntry* EffectEntry = CreateWidget<UProtoActiveEffectEntry>(GetOwningPlayer(), ActiveEffectEntryClass);
			if (!IsValid(EffectEntry))
			{
				continue;
			}

			EffectEntry->SetActiveEffectText(ActiveEffect.DisplayName, GetRpgActiveEffectDurationText(ActiveEffect));
			if (UScrollBoxSlot* EffectSlot = Cast<UScrollBoxSlot>(ActiveEffectsScrollBox->AddChild(EffectEntry)))
			{
				EffectSlot->SetPadding(ActiveEffectEntryPadding);
				EffectSlot->SetHorizontalAlignment(ActiveEffectEntryHorizontalAlignment);
				EffectSlot->SetVerticalAlignment(ActiveEffectEntryVerticalAlignment);
			}
		}

		for (const FProtoDependencyEffect& DependencyEffect : ActiveEffectComponent->GetDependencies())
		{
			UProtoActiveEffectEntry* EffectEntry = CreateWidget<UProtoActiveEffectEntry>(GetOwningPlayer(), ActiveEffectEntryClass);
			if (!IsValid(EffectEntry))
			{
				continue;
			}

			EffectEntry->SetActiveEffectText(GetDependencyEffectNameText(DependencyEffect), GetDependencyEffectDurationText(DependencyEffect));
			EffectEntry->SetDependencyProvisionData(DependencyEffect.SourceProvisionData);
			EffectEntry->OnDependencyRightClicked.AddUniqueDynamic(this, &ThisClass::HandleDependencyEntryRightClicked);
			if (UScrollBoxSlot* EffectSlot = Cast<UScrollBoxSlot>(ActiveEffectsScrollBox->AddChild(EffectEntry)))
			{
				EffectSlot->SetPadding(ActiveEffectEntryPadding);
				EffectSlot->SetHorizontalAlignment(ActiveEffectEntryHorizontalAlignment);
				EffectSlot->SetVerticalAlignment(ActiveEffectEntryVerticalAlignment);
			}
		}
	}

	if (IsValid(AbilitySystemComponent))
	{
		const TArray<FActiveGameplayEffectHandle> ActiveEffectHandles = AbilitySystemComponent->GetActiveEffects(FGameplayEffectQuery());
		for (const FActiveGameplayEffectHandle& ActiveEffectHandle : ActiveEffectHandles)
		{
			const FActiveGameplayEffect* ActiveEffect = AbilitySystemComponent->GetActiveGameplayEffect(ActiveEffectHandle);
			if (!ActiveEffect || !ActiveEffect->Spec.Def)
			{
				continue;
			}

			UProtoActiveEffectEntry* EffectEntry = CreateWidget<UProtoActiveEffectEntry>(GetOwningPlayer(), ActiveEffectEntryClass);
			if (!IsValid(EffectEntry))
			{
				continue;
			}

			EffectEntry->SetActiveEffectText(GetActiveEffectNameText(*ActiveEffect), GetActiveEffectDurationText(*ActiveEffect));
			if (UScrollBoxSlot* EffectSlot = Cast<UScrollBoxSlot>(ActiveEffectsScrollBox->AddChild(EffectEntry)))
			{
				EffectSlot->SetPadding(ActiveEffectEntryPadding);
				EffectSlot->SetHorizontalAlignment(ActiveEffectEntryHorizontalAlignment);
				EffectSlot->SetVerticalAlignment(ActiveEffectEntryVerticalAlignment);
			}
		}
	}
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

void UProtoConditionMenu::HandleActiveEffectsChanged()
{
	RefreshActiveEffects();
}

void UProtoConditionMenu::HandleDependencyEntryRightClicked(UProtoProvisionData* DependencyProvisionData)
{
	if (!IsValid(DependencyProvisionData)
		|| !IsValid(ActiveEffectComponent)
		|| !IsValid(InventoryComponent)
		|| !IsValid(InventoryComponent->FindAddictionMenderProvision()))
	{
		return;
	}

	PendingDependencyProvisionData = DependencyProvisionData;

	if (!AddictionCurePopupClass)
	{
		HandleAddictionCureMendSelected();
		return;
	}

	UProtoAddictionCurePopup* AddictionCurePopup = CreateWidget<UProtoAddictionCurePopup>(GetOwningPlayer(), AddictionCurePopupClass);
	if (!IsValid(AddictionCurePopup))
	{
		return;
	}

	AddictionCurePopup->OnMendSelected.AddUniqueDynamic(this, &ThisClass::HandleAddictionCureMendSelected);
	AddictionCurePopup->OnCanceledSelected.AddUniqueDynamic(this, &ThisClass::HandleAddictionCureCanceled);
	AddictionCurePopup->AddToViewport(100);
}

void UProtoConditionMenu::HandleAddictionCureMendSelected()
{
	if (IsValid(InventoryComponent) && IsValid(ActiveEffectComponent) && IsValid(PendingDependencyProvisionData))
	{
		InventoryComponent->UseAddictionMenderOnDependency(ActiveEffectComponent, PendingDependencyProvisionData);
	}

	PendingDependencyProvisionData = nullptr;
	RefreshActiveEffects();
}

void UProtoConditionMenu::HandleAddictionCureCanceled()
{
	PendingDependencyProvisionData = nullptr;
}

void UProtoConditionMenu::HandleBodyButtonClicked()
{
	ShowBodyConditionPage();
}

void UProtoConditionMenu::HandleConditionOverviewButtonClicked()
{
	ShowConditionOverviewPage();
}

void UProtoConditionMenu::BindActiveEffectComponent(UProtoActiveEffectComponent* NewActiveEffectComponent)
{
	if (ActiveEffectComponent == NewActiveEffectComponent)
	{
		return;
	}

	if (IsValid(ActiveEffectComponent))
	{
		ActiveEffectComponent->OnActiveEffectsChanged.RemoveDynamic(this, &ThisClass::HandleActiveEffectsChanged);
	}

	ActiveEffectComponent = NewActiveEffectComponent;

	if (IsValid(ActiveEffectComponent))
	{
		ActiveEffectComponent->OnActiveEffectsChanged.AddUniqueDynamic(this, &ThisClass::HandleActiveEffectsChanged);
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

void UProtoConditionMenu::ShowConditionOverviewPage()
{
	if (IsValid(ConditionMenuSwitcher))
	{
		ConditionMenuSwitcher->SetActiveWidgetIndex(0);
	}
}

void UProtoConditionMenu::ShowBodyConditionPage()
{
	RefreshBodyPartValues();

	if (IsValid(ConditionMenuSwitcher))
	{
		ConditionMenuSwitcher->SetActiveWidgetIndex(1);
	}
}

FText UProtoConditionMenu::GetActiveEffectNameText(const FActiveGameplayEffect& ActiveEffect) const
{
	const UGameplayEffect* GameplayEffect = ActiveEffect.Spec.Def;
	if (!IsValid(GameplayEffect))
	{
		return NSLOCTEXT("ProtoConditionMenu", "UnknownActiveEffectName", "Unknown Effect");
	}

	return GameplayEffect->GetClass()->GetDisplayNameText();
}

FText UProtoConditionMenu::GetActiveEffectDurationText(const FActiveGameplayEffect& ActiveEffect) const
{
	const float Duration = ActiveEffect.GetDuration();
	if (Duration < 0.f)
	{
		return NSLOCTEXT("ProtoConditionMenu", "InfiniteActiveEffectDuration", "Permanent");
	}

	const UWorld* World = GetWorld();
	const float RemainingTime = World ? ActiveEffect.GetTimeRemaining(World->GetTimeSeconds()) : Duration;
	return FText::Format(
		NSLOCTEXT("ProtoConditionMenu", "TimedActiveEffectDuration", "{0}s"),
		FText::AsNumber(FMath::Max(0, FMath::CeilToInt(RemainingTime))));
}

FText UProtoConditionMenu::GetRpgActiveEffectDurationText(const FProtoActiveEffect& ActiveEffect) const
{
	return FText::Format(
		NSLOCTEXT("ProtoConditionMenu", "TimedRpgActiveEffectDuration", "{0}s"),
		FText::AsNumber(FMath::Max(0, FMath::CeilToInt(ActiveEffect.RemainingSeconds))));
}

FText UProtoConditionMenu::GetDependencyEffectNameText(const FProtoDependencyEffect& DependencyEffect) const
{
	if (DependencyEffect.bWithdrawalActive)
	{
		return FText::Format(
			NSLOCTEXT("ProtoConditionMenu", "WithdrawalEffectNameFormat", "Withdrawal: {0}"),
			DependencyEffect.DisplayName);
	}

	return FText::Format(
		NSLOCTEXT("ProtoConditionMenu", "DependencyEffectNameFormat", "Dependency: {0}"),
		DependencyEffect.DisplayName);
}

FText UProtoConditionMenu::GetDependencyEffectDurationText(const FProtoDependencyEffect& DependencyEffect) const
{
	if (DependencyEffect.bWithdrawalActive)
	{
		return NSLOCTEXT("ProtoConditionMenu", "WithdrawalActiveDuration", "Active");
	}

	return FText::Format(
		NSLOCTEXT("ProtoConditionMenu", "DependencyWithdrawalTimeFormat", "{0}s"),
		FText::AsNumber(FMath::Max(0, FMath::CeilToInt(DependencyEffect.SecondsUntilWithdrawal))));
}
