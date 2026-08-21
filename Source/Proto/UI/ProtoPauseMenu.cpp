// Sarillo Creative Co.

#include "UI/ProtoPauseMenu.h"

#include "Blueprint/WidgetTree.h"
#include "Components/Button.h"
#include "Components/Widget.h"
#include "Components/WidgetSwitcher.h"
#include "Kismet/GameplayStatics.h"
#include "UI/Popups/ProtoConfirmationPopup.h"
#include "UI/SaveLoad/ProtoSaveLoadMenu.h"
#include "UI/Settings/ProtoActionMappingMenu.h"
#include "UI/Settings/ProtoAudioSettingsMenu.h"
#include "UI/Settings/ProtoControlsSettingsMenu.h"
#include "UI/Settings/ProtoDisplaySettingsMenu.h"
#include "UI/Settings/ProtoGameplaySettingsMenu.h"

void UProtoPauseMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(WidgetTree))
	{
		WidgetTree->ForEachWidget([](UWidget* Widget)
		{
			if (UButton* Button = Cast<UButton>(Widget))
			{
				Button->IsFocusable = false;
			}
		});
	}

	if (IsValid(ContinueButton))
	{
		ContinueButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleContinueButtonClicked);
	}

	if (IsValid(SaveButton))
	{
		SaveButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleSaveButtonClicked);
	}

	if (IsValid(SettingsButton))
	{
		SettingsButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleSettingsButtonClicked);
	}

	if (IsValid(QuitButton))
	{
		QuitButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleQuitButtonClicked);
	}

	if (IsValid(BackButton))
	{
		BackButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleBackButtonClicked);
	}

	if (IsValid(GameplayButton))
	{
		GameplayButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleGameplayButtonClicked);
	}

	if (IsValid(DisplayButton))
	{
		DisplayButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleDisplayButtonClicked);
	}

	if (IsValid(AudioButton))
	{
		AudioButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleAudioButtonClicked);
	}

	if (IsValid(ControlsButton))
	{
		ControlsButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleControlsButtonClicked);
	}

	if (IsValid(SaveLoadMenu))
	{
		SaveLoadMenu->OnBackRequested.AddUniqueDynamic(this, &ThisClass::HandleSaveLoadBackRequested);
	}

	if (IsValid(ControlsMenu))
	{
		ControlsMenu->OnActionMappingRequested.AddUniqueDynamic(this, &ThisClass::HandleActionMappingRequested);
	}
}

void UProtoPauseMenu::NativeConstruct()
{
	Super::NativeConstruct();
	SetMenuState(EProtoPauseMenuState::Primary);
}

void UProtoPauseMenu::HandleContinueButtonClicked()
{
	OnCloseRequested.Broadcast();
}

void UProtoPauseMenu::HandleSaveButtonClicked()
{
	ShowSaveMenu();
}

void UProtoPauseMenu::HandleSettingsButtonClicked()
{
	SetMenuState(EProtoPauseMenuState::SettingsButtons);
}

void UProtoPauseMenu::HandleQuitButtonClicked()
{
	ShowConfirmationPopup(QuitConfirmMessage);
}

void UProtoPauseMenu::HandleBackButtonClicked()
{
	if (MenuState == EProtoPauseMenuState::SettingsMenu)
	{
		if (IsValid(MenuSwitcher) && IsValid(ProtoActionMappingMenu) && MenuSwitcher->GetActiveWidget() == ProtoActionMappingMenu && IsValid(ControlsMenu))
		{
			ShowSettingsMenu(ControlsMenu);
			return;
		}

		SetMenuState(EProtoPauseMenuState::SettingsButtons);
		return;
	}

	SetMenuState(EProtoPauseMenuState::Primary);
}

void UProtoPauseMenu::HandleGameplayButtonClicked()
{
	ShowSettingsMenu(GameplayMenu);
}

void UProtoPauseMenu::HandleDisplayButtonClicked()
{
	ShowSettingsMenu(DisplayMenu);
}

void UProtoPauseMenu::HandleAudioButtonClicked()
{
	ShowSettingsMenu(AudioMenu);
}

void UProtoPauseMenu::HandleControlsButtonClicked()
{
	ShowSettingsMenu(ControlsMenu);
}

void UProtoPauseMenu::HandleActionMappingRequested()
{
	ShowActionMappingMenu();
}

void UProtoPauseMenu::HandleSaveLoadBackRequested()
{
	SetMenuState(EProtoPauseMenuState::Primary);
}

void UProtoPauseMenu::HandleQuitConfirmed()
{
	UGameplayStatics::SetGamePaused(this, false);
	if (MainMenuMapName != NAME_None)
	{
		UGameplayStatics::OpenLevel(this, MainMenuMapName);
	}
}

void UProtoPauseMenu::SetMenuState(EProtoPauseMenuState NewMenuState)
{
	MenuState = NewMenuState;

	const bool bPrimaryEnabled = MenuState == EProtoPauseMenuState::Primary;
	if (IsValid(PrimaryButtonBox))
	{
		PrimaryButtonBox->SetIsEnabled(bPrimaryEnabled);
	}

	if (IsValid(SecondaryButtonBorder))
	{
		SecondaryButtonBorder->SetVisibility(
			MenuState == EProtoPauseMenuState::SettingsButtons || MenuState == EProtoPauseMenuState::SettingsMenu
				? ESlateVisibility::Visible
				: ESlateVisibility::Collapsed);
	}

	if (IsValid(BackButton))
	{
		BackButton->SetVisibility(
			MenuState == EProtoPauseMenuState::SettingsButtons || MenuState == EProtoPauseMenuState::SettingsMenu
				? ESlateVisibility::Visible
				: ESlateVisibility::Collapsed);
	}

	if (IsValid(MenuSwitcher))
	{
		MenuSwitcher->SetVisibility(
			MenuState == EProtoPauseMenuState::SaveMenu || MenuState == EProtoPauseMenuState::SettingsMenu
				? ESlateVisibility::Visible
				: ESlateVisibility::Collapsed);
	}

	if (MenuState == EProtoPauseMenuState::SettingsButtons)
	{
		RefreshSettingsButtonStates(nullptr);
	}
}

void UProtoPauseMenu::ShowSaveMenu()
{
	if (IsValid(MenuSwitcher) && IsValid(SaveLoadMenu))
	{
		MenuSwitcher->SetActiveWidget(SaveLoadMenu);
		SaveLoadMenu->OpenSaveMode();
	}

	SetMenuState(EProtoPauseMenuState::SaveMenu);
}

void UProtoPauseMenu::ShowSettingsMenu(UWidget* SettingsMenu)
{
	if (!IsValid(SettingsMenu))
	{
		UE_LOG(LogTemp, Warning, TEXT("Pause menu settings page is not assigned."));
		return;
	}

	if (IsValid(MenuSwitcher))
	{
		MenuSwitcher->SetActiveWidget(SettingsMenu);
	}

	SetMenuState(EProtoPauseMenuState::SettingsMenu);
	RefreshSettingsButtonStates(SettingsMenu);
}

void UProtoPauseMenu::ShowActionMappingMenu()
{
	if (!IsValid(ProtoActionMappingMenu))
	{
		UE_LOG(LogTemp, Warning, TEXT("ProtoActionMappingMenu is not assigned."));
		return;
	}

	if (IsValid(MenuSwitcher))
	{
		MenuSwitcher->SetActiveWidget(ProtoActionMappingMenu);
	}

	SetMenuState(EProtoPauseMenuState::SettingsMenu);
	RefreshSettingsButtonStates(ControlsMenu);
}

void UProtoPauseMenu::RefreshSettingsButtonStates(UWidget* ActiveSettingsMenu)
{
	if (IsValid(GameplayButton))
	{
		GameplayButton->SetIsEnabled(ActiveSettingsMenu != GameplayMenu);
	}
	if (IsValid(DisplayButton))
	{
		DisplayButton->SetIsEnabled(ActiveSettingsMenu != DisplayMenu);
	}
	if (IsValid(AudioButton))
	{
		AudioButton->SetIsEnabled(ActiveSettingsMenu != AudioMenu);
	}
	if (IsValid(ControlsButton))
	{
		ControlsButton->SetIsEnabled(ActiveSettingsMenu != ControlsMenu);
	}
}

void UProtoPauseMenu::ShowConfirmationPopup(const FText& Message)
{
	if (!ConfirmationPopupClass)
	{
		return;
	}

	UProtoConfirmationPopup* ConfirmationPopup = CreateWidget<UProtoConfirmationPopup>(GetOwningPlayer(), ConfirmationPopupClass);
	if (!IsValid(ConfirmationPopup))
	{
		return;
	}

	ConfirmationPopup->ConfigurePopup(Message, ConfirmText, CancelText);
	ConfirmationPopup->OnConfirmed.AddUniqueDynamic(this, &ThisClass::HandleQuitConfirmed);
	ConfirmationPopup->AddToViewport(100);
}
