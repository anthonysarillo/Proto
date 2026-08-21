// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoPauseMenu.generated.h"

class UButton;
class UProtoActionMappingMenu;
class UProtoAudioSettingsMenu;
class UProtoConfirmationPopup;
class UProtoControlsSettingsMenu;
class UProtoDisplaySettingsMenu;
class UProtoGameplaySettingsMenu;
class UProtoSaveLoadMenu;
class UWidget;
class UWidgetSwitcher;

UENUM()
enum class EProtoPauseMenuState : uint8
{
	Primary,
	SettingsButtons,
	SettingsMenu,
	SaveMenu
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoPauseMenuCloseRequested);

UCLASS()
class PROTO_API UProtoPauseMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;
	virtual void NativeConstruct() override;

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|PauseMenu")
	FOnProtoPauseMenuCloseRequested OnCloseRequested;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> ContinueButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> SaveButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> SettingsButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> QuitButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> BackButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> GameplayButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> DisplayButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> AudioButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> ControlsButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidgetSwitcher> MenuSwitcher;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoSaveLoadMenu> SaveLoadMenu;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidget> PrimaryButtonBox;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidget> SecondaryButtonBorder;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoGameplaySettingsMenu> GameplayMenu;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoDisplaySettingsMenu> DisplayMenu;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoAudioSettingsMenu> AudioMenu;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoControlsSettingsMenu> ControlsMenu;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoActionMappingMenu> ProtoActionMappingMenu;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|UI|PauseMenu", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UProtoConfirmationPopup> ConfirmationPopupClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|PauseMenu", meta=(AllowPrivateAccess="true"))
	FName MainMenuMapName = TEXT("ProtoMainMenuMap");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|PauseMenu", meta=(AllowPrivateAccess="true"))
	FText QuitConfirmMessage = NSLOCTEXT("ProtoPauseMenu", "QuitConfirmMessage", "Return to the main menu?");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|PauseMenu", meta=(AllowPrivateAccess="true"))
	FText ConfirmText = NSLOCTEXT("ProtoPauseMenu", "ConfirmText", "Yes");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|PauseMenu", meta=(AllowPrivateAccess="true"))
	FText CancelText = NSLOCTEXT("ProtoPauseMenu", "CancelText", "No");

	EProtoPauseMenuState MenuState = EProtoPauseMenuState::Primary;

	UFUNCTION()
	void HandleContinueButtonClicked();

	UFUNCTION()
	void HandleSaveButtonClicked();

	UFUNCTION()
	void HandleSettingsButtonClicked();

	UFUNCTION()
	void HandleQuitButtonClicked();

	UFUNCTION()
	void HandleBackButtonClicked();

	UFUNCTION()
	void HandleGameplayButtonClicked();

	UFUNCTION()
	void HandleDisplayButtonClicked();

	UFUNCTION()
	void HandleAudioButtonClicked();

	UFUNCTION()
	void HandleControlsButtonClicked();

	UFUNCTION()
	void HandleActionMappingRequested();

	UFUNCTION()
	void HandleSaveLoadBackRequested();

	UFUNCTION()
	void HandleQuitConfirmed();

	void SetMenuState(EProtoPauseMenuState NewMenuState);
	void ShowSaveMenu();
	void ShowSettingsMenu(UWidget* SettingsMenu);
	void ShowActionMappingMenu();
	void RefreshSettingsButtonStates(UWidget* ActiveSettingsMenu);
	void ShowConfirmationPopup(const FText& Message);
};
