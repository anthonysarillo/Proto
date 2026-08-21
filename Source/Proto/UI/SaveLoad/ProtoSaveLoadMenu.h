// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Save/ProtoSaveTypes.h"
#include "ProtoSaveLoadMenu.generated.h"

class UButton;
class UScrollBox;
class UTextBlock;
class UProtoConfirmationPopup;
class UProtoSaveEntry;

UENUM(BlueprintType)
enum class EProtoSaveLoadMenuMode : uint8
{
	Load,
	Save
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoSaveLoadMenuBackRequested);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoSaveLoadMenuLoadStarted);

UCLASS()
class PROTO_API UProtoSaveLoadMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;
	virtual void NativeDestruct() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Save")
	void OpenLoadMode();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Save")
	void OpenSaveMode();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Save")
	void RefreshSaveEntries();

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Save")
	FOnProtoSaveLoadMenuBackRequested OnBackRequested;

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Save")
	FOnProtoSaveLoadMenuLoadStarted OnLoadStarted;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> SaveLoadTitleText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> NewSaveButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UScrollBox> SaveScrollBox;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> EmptySavesText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> BackButton;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|UI|Save", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UProtoSaveEntry> SaveEntryClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|UI|Save", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UProtoConfirmationPopup> ConfirmationPopupClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Save", meta=(AllowPrivateAccess="true"))
	FText LoadTitleText = NSLOCTEXT("ProtoSave", "LoadGameTitle", "Load Game");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Save", meta=(AllowPrivateAccess="true"))
	FText SaveTitleText = NSLOCTEXT("ProtoSave", "SaveGameTitle", "Save Game");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Save", meta=(AllowPrivateAccess="true"))
	FText EmptySavesMessage = NSLOCTEXT("ProtoSave", "EmptySavesMessage", "No saves found.");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Save", meta=(AllowPrivateAccess="true"))
	FText OverwriteSaveMessage = NSLOCTEXT("ProtoSave", "OverwriteSaveMessage", "Are you sure you want to overwrite this save?");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Save", meta=(AllowPrivateAccess="true"))
	FText DeleteSaveMessage = NSLOCTEXT("ProtoSave", "DeleteSaveMessage", "Are you sure you want to delete this save?");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Save", meta=(AllowPrivateAccess="true"))
	FText ConfirmText = NSLOCTEXT("ProtoSave", "ConfirmText", "Yes");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Save", meta=(AllowPrivateAccess="true"))
	FText CancelText = NSLOCTEXT("ProtoSave", "CancelText", "No");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Save", meta=(AllowPrivateAccess="true"))
	FMargin SaveEntryPadding = FMargin(0.f);

	UPROPERTY(Transient)
	FProtoSaveMetadata PendingSaveMetadata;

	EProtoSaveLoadMenuMode CurrentMode = EProtoSaveLoadMenuMode::Load;

	UFUNCTION()
	void HandleNewSaveButtonClicked();

	UFUNCTION()
	void HandleBackButtonClicked();

	UFUNCTION()
	void HandleSaveEntrySelected(const FProtoSaveMetadata& SaveMetadata);

	UFUNCTION()
	void HandleSaveEntryRightClicked(const FProtoSaveMetadata& SaveMetadata);

	UFUNCTION()
	void HandleOverwriteConfirmed();

	UFUNCTION()
	void HandleDeleteConfirmed();

	void SetMenuMode(EProtoSaveLoadMenuMode NewMode);
	void LoadSave(const FProtoSaveMetadata& SaveMetadata);
	void ShowConfirmationPopup(const FText& Message, FName ConfirmHandlerName);
};
