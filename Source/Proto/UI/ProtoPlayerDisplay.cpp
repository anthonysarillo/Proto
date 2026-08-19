// Sarillo Creative Co.


#include "ProtoPlayerDisplay.h"

#include "Components/TextBlock.h"
#include "Components/WidgetSwitcher.h"
#include "UI/PlayerDisplay/ProtoEquippedWeaponDisplay.h"

void UProtoPlayerDisplay::SetOwningProtoPlayer(AProtoPlayer* NewOwningProtoPlayer)
{
	if (IsValid(EquippedWeaponDisplay))
	{
		EquippedWeaponDisplay->SetOwningProtoPlayer(NewOwningProtoPlayer);
	}
}

void UProtoPlayerDisplay::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (IsValid(EquippedWeaponDisplay))
	{
		EquippedWeaponDisplay->RefreshEquippedWeaponDisplay();
	}
}

void UProtoPlayerDisplay::ShowContactPrompt(const FText& ActionText, const FText& DisplayName, const FText& DetailText)
{
	if (!IsValid(ContactSwitcher) || !IsValid(ContactPromptWidget) || !IsValid(ContactActionText) ||
		!IsValid(ContactDisplayNameText) || !IsValid(ContactDetailText))
	{
		return;
	}

	ContactActionText->SetText(ActionText);
	ContactDisplayNameText->SetText(DisplayName);
	ContactDetailText->SetText(DetailText);
	ContactDetailText->SetVisibility(DetailText.IsEmpty() ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);

	ContactSwitcher->SetActiveWidget(ContactPromptWidget);
	ContactSwitcher->SetVisibility(ESlateVisibility::HitTestInvisible);
}

void UProtoPlayerDisplay::HideContactPrompt()
{
	HideContactSwitcher();
}

void UProtoPlayerDisplay::ShowCombatPrompt(const FText& CombatText)
{
	if (!IsValid(ContactSwitcher) || !IsValid(CombatPromptWidget) || !IsValid(CombatPromptText))
	{
		return;
	}

	CombatPromptText->SetText(CombatText);
	ContactSwitcher->SetActiveWidget(CombatPromptWidget);
	ContactSwitcher->SetVisibility(ESlateVisibility::HitTestInvisible);
}

void UProtoPlayerDisplay::HideContactSwitcher()
{
	if (IsValid(ContactActionText))
	{
		ContactActionText->SetText(FText::GetEmpty());
	}

	if (IsValid(ContactDisplayNameText))
	{
		ContactDisplayNameText->SetText(FText::GetEmpty());
	}

	if (IsValid(ContactDetailText))
	{
		ContactDetailText->SetText(FText::GetEmpty());
		ContactDetailText->SetVisibility(ESlateVisibility::Collapsed);
	}

	if (IsValid(CombatPromptText))
	{
		CombatPromptText->SetText(FText::GetEmpty());
	}

	if (IsValid(ContactSwitcher))
	{
		ContactSwitcher->SetVisibility(ESlateVisibility::Collapsed);
	}
}
