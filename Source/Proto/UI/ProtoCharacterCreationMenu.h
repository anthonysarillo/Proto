// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Characters/Player/Components/ProtoHumanComponent.h"
#include "Subsystems/ProtoCharacterCreationSubsystem.h"
#include "ProtoCharacterCreationMenu.generated.h"

class UButton;
class UEditableTextBox;
class UProtoCharacterCreationTalentEntry;
class UProtoConfirmationPopup;
class UProtoTalentData;
class UScrollBox;
class UTextBlock;
class UWidget;
class UWidgetSwitcher;
class AProtoCharacterCreationPreviewActor;
class UProtoAppearanceData;

UCLASS()
class PROTO_API UProtoCharacterCreationMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;
	virtual void NativeConstruct() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|CharacterCreation")
	void OpenCharacterCreation(FName NewGameMapName);

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidgetSwitcher> CharacterCreationSwitcher;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidget> IdentityPage;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidget> HumanPage;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidget> TagTalentsPage;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UEditableTextBox> CharacterNameTextBox;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> MaleButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> FemaleButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> AfricanAmericanRaceButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> AsianRaceButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> CaucasianRaceButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> HispanicRaceButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> ConfirmIdentityButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> HumanPointsText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> HeartValueText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> HeartPlusButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> HeartMinusButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> UtilityValueText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> UtilityPlusButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> UtilityMinusButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> MuscleValueText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> MusclePlusButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> MuscleMinusButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> AcumenValueText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> AcumenPlusButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> AcumenMinusButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> NerveValueText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> NervePlusButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> NerveMinusButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> ConfirmHumanButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> TaggedTalentsText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UScrollBox> TagTalentsScrollBox;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> ConfirmTagTalentsButton;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|UI|CharacterCreation", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UProtoConfirmationPopup> ConfirmationPopupClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|UI|CharacterCreation", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UProtoCharacterCreationTalentEntry> TagTalentEntryClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|CharacterCreation", meta=(AllowPrivateAccess="true"))
	TArray<TObjectPtr<UProtoTalentData>> AvailableTalents;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|CharacterCreation", meta=(AllowPrivateAccess="true", ClampMin="0"))
	FMargin TagTalentEntryPadding = FMargin(0.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|CharacterCreation", meta=(AllowPrivateAccess="true", ClampMin="1"))
	int32 StartingHumanValue = 5;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|CharacterCreation", meta=(AllowPrivateAccess="true", ClampMin="0"))
	int32 BonusHumanPoints = 5;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|CharacterCreation", meta=(AllowPrivateAccess="true", ClampMin="1"))
	int32 MinHumanValue = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|CharacterCreation", meta=(AllowPrivateAccess="true", ClampMin="1"))
	int32 MaxHumanValue = 10;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|CharacterCreation", meta=(AllowPrivateAccess="true", ClampMin="1"))
	int32 RequiredTaggedTalents = 3;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|CharacterCreation", meta=(AllowPrivateAccess="true"))
	FText FinalConfirmationMessage = NSLOCTEXT("ProtoCharacterCreationMenu", "FinalConfirmationMessage", "Is this the character you want to start a new game with?");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|CharacterCreation", meta=(AllowPrivateAccess="true"))
	FText ConfirmText = NSLOCTEXT("ProtoCharacterCreationMenu", "ConfirmText", "Yes");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|CharacterCreation", meta=(AllowPrivateAccess="true"))
	FText CancelText = NSLOCTEXT("ProtoCharacterCreationMenu", "CancelText", "No");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|CharacterCreation|Preview", meta=(AllowPrivateAccess="true"))
	FName PreviewActorTag = TEXT("CharacterCreationPreview");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|CharacterCreation|Appearance", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoAppearanceData> MaleAfricanAmericanAppearanceData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|CharacterCreation|Appearance", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoAppearanceData> MaleAsianAppearanceData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|CharacterCreation|Appearance", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoAppearanceData> MaleCaucasianAppearanceData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|CharacterCreation|Appearance", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoAppearanceData> MaleHispanicAppearanceData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|CharacterCreation|Appearance", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoAppearanceData> FemaleAfricanAmericanAppearanceData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|CharacterCreation|Appearance", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoAppearanceData> FemaleAsianAppearanceData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|CharacterCreation|Appearance", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoAppearanceData> FemaleCaucasianAppearanceData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|CharacterCreation|Appearance", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoAppearanceData> FemaleHispanicAppearanceData;

	FName PendingNewGameMapName = NAME_None;
	EProtoCharacterSex SelectedSex = EProtoCharacterSex::None;
	EProtoCharacterRace SelectedRace = EProtoCharacterRace::None;
	TMap<EProtoHumanAttribute, int32> HumanValues;
	TArray<TObjectPtr<UProtoTalentData>> SelectedTagTalents;

	UPROPERTY(Transient)
	TObjectPtr<AProtoCharacterCreationPreviewActor> PreviewActor;

	UFUNCTION()
	void HandleCharacterNameChanged(const FText& NewText);

	UFUNCTION()
	void HandleMaleClicked();

	UFUNCTION()
	void HandleFemaleClicked();

	UFUNCTION()
	void HandleAfricanAmericanRaceClicked();

	UFUNCTION()
	void HandleAsianRaceClicked();

	UFUNCTION()
	void HandleCaucasianRaceClicked();

	UFUNCTION()
	void HandleHispanicRaceClicked();

	UFUNCTION()
	void HandleConfirmIdentityClicked();

	UFUNCTION()
	void HandleHeartPlusClicked();

	UFUNCTION()
	void HandleHeartMinusClicked();

	UFUNCTION()
	void HandleUtilityPlusClicked();

	UFUNCTION()
	void HandleUtilityMinusClicked();

	UFUNCTION()
	void HandleMusclePlusClicked();

	UFUNCTION()
	void HandleMuscleMinusClicked();

	UFUNCTION()
	void HandleAcumenPlusClicked();

	UFUNCTION()
	void HandleAcumenMinusClicked();

	UFUNCTION()
	void HandleNervePlusClicked();

	UFUNCTION()
	void HandleNerveMinusClicked();

	UFUNCTION()
	void HandleConfirmHumanClicked();

	UFUNCTION()
	void HandleTagTalentClicked(UProtoTalentData* TalentData);

	UFUNCTION()
	void HandleConfirmTagTalentsClicked();

	UFUNCTION()
	void HandleFinalConfirmationAccepted();

	void ResetCreationState();
	void ShowPage(UWidget* PageWidget);
	void RefreshIdentityState();
	void RefreshHumanState();
	void RefreshTagTalentState();
	void RefreshAppearancePreview();
	AProtoCharacterCreationPreviewActor* ResolvePreviewActor();
	UProtoAppearanceData* ResolveSelectedAppearanceData() const;
	void ChangeHumanValue(EProtoHumanAttribute HumanAttribute, int32 Delta);
	int32 GetHumanValue(EProtoHumanAttribute HumanAttribute) const;
	int32 GetTotalHumanBudget() const;
	int32 GetSpentHumanPoints() const;
	int32 GetRemainingHumanPoints() const;
	FProtoSavedHumanState MakeHumanState() const;
	FProtoCharacterCreationData MakeCreationData() const;
};
