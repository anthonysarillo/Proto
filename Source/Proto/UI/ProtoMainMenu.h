// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Save/ProtoSaveTypes.h"
#include "ProtoMainMenu.generated.h"

class UButton;
class UProtoActionMappingMenu;
class UProtoAudioSettingsMenu;
class UProtoCharacterCreationMenu;
class UProtoConfirmationPopup;
class UProtoControlsSettingsMenu;
class UProtoDisplaySettingsMenu;
class UProtoGameplaySettingsMenu;
class UProtoSaveLoadMenu;
class UWidget;
class UWidgetSwitcher;

UENUM()
enum class EProtoMainMenuState : uint8
{
	Primary,
	SettingsButtons,
	SettingsMenu,
	LoadMenu
};

UCLASS()
class PROTO_API UProtoMainMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;
	virtual void NativeConstruct() override;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> ContinueGameButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> NewGameButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> LoadGameButton;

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

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|UI|MainMenu", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UProtoCharacterCreationMenu> CharacterCreationMenuClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|UI|MainMenu", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UProtoConfirmationPopup> ConfirmationPopupClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|MainMenu", meta=(AllowPrivateAccess="true"))
	FName NewGameMapName = TEXT("ProtoTestMap");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|MainMenu", meta=(AllowPrivateAccess="true"))
	FText ContinueConfirmMessage = NSLOCTEXT("ProtoMainMenu", "ContinueConfirmMessage", "Continue from most recent saved game?");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|MainMenu", meta=(AllowPrivateAccess="true"))
	FText NewGameConfirmMessage = NSLOCTEXT("ProtoMainMenu", "NewGameConfirmMessage", "Creating a new game may delete any unsaved progress.");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|MainMenu", meta=(AllowPrivateAccess="true"))
	FText LoadGameConfirmMessage = NSLOCTEXT("ProtoMainMenu", "LoadGameConfirmMessage", "Open the load game menu?");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|MainMenu", meta=(AllowPrivateAccess="true"))
	FText QuitConfirmMessage = NSLOCTEXT("ProtoMainMenu", "QuitConfirmMessage", "Quit the game?");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|MainMenu", meta=(AllowPrivateAccess="true"))
	FText ConfirmText = NSLOCTEXT("ProtoMainMenu", "ConfirmText", "Yes");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|MainMenu", meta=(AllowPrivateAccess="true"))
	FText CancelText = NSLOCTEXT("ProtoMainMenu", "CancelText", "No");

	UPROPERTY(Transient)
	FProtoSaveMetadata PendingContinueMetadata;

	UPROPERTY(Transient)
	TObjectPtr<UProtoCharacterCreationMenu> CharacterCreationMenu;

	EProtoMainMenuState MenuState = EProtoMainMenuState::Primary;

	UFUNCTION()
	void HandleContinueGameButtonClicked();

	UFUNCTION()
	void HandleNewGameButtonClicked();

	UFUNCTION()
	void HandleLoadGameButtonClicked();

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
	void HandleContinueConfirmed();

	UFUNCTION()
	void HandleNewGameConfirmed();

	UFUNCTION()
	void HandleLoadGameConfirmed();

	UFUNCTION()
	void HandleQuitConfirmed();

	void RefreshContinueButton();
	void SetMenuState(EProtoMainMenuState NewMenuState);
	void ShowLoadMenu();
	void ShowSettingsMenu(UWidget* SettingsMenu);
	void ShowActionMappingMenu();
	void ShowCharacterCreationMenu();
	void RefreshSettingsButtonStates(UWidget* ActiveSettingsMenu);
	void StartNewGame();
	void LoadSave(const FProtoSaveMetadata& SaveMetadata);
	void ShowConfirmationPopup(const FText& Message, FName ConfirmHandlerName);
};
