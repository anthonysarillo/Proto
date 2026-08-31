// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoAttributeMenu.generated.h"

class AProtoPlayerState;
class UButton;
class UProtoChallengesMenu;
class UProtoConditionMenu;
class UProtoHumanMenu;
class UProtoPerksMenu;
class UProtoTalentsMenu;
class UWidget;
class UWidgetSwitcher;

UENUM()
enum class EProtoAttributeMenuPage : uint8
{
	Condition,
	Human,
	Talents,
	Perks,
	Challenges
};

UCLASS()
class PROTO_API UProtoAttributeMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Attributes")
	void SetProtoPlayerState(AProtoPlayerState* NewPlayerState);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Attributes")
	void ShowLastOpenedMenu();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Attributes")
	void ShowTalentsMenu();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Attributes")
	void ShowHumanMenu();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Attributes")
	void ShowPerksMenu();

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> ConditionButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> HumanButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> TalentsButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> PerksButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> ChallengesButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidgetSwitcher> AttributeMenuSwitcher;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoConditionMenu> ConditionMenu;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoHumanMenu> HumanMenu;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoTalentsMenu> TalentsMenu;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoPerksMenu> PerksMenu;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoChallengesMenu> ChallengesMenu;

	UPROPERTY(Transient)
	TObjectPtr<AProtoPlayerState> PlayerState;

	UPROPERTY(Transient)
	EProtoAttributeMenuPage LastOpenedPage = EProtoAttributeMenuPage::Condition;

	UPROPERTY(Transient)
	bool bHasOpenedAttributeMenuPage = false;

	UFUNCTION()
	void HandleConditionButtonClicked();

	UFUNCTION()
	void HandleHumanButtonClicked();

	UFUNCTION()
	void HandleTalentsButtonClicked();

	UFUNCTION()
	void HandlePerksButtonClicked();

	UFUNCTION()
	void HandleChallengesButtonClicked();

	UFUNCTION()
	void HandleTalentChangesAccepted();

	UFUNCTION()
	void HandleHumanAttributePointGranted();

	void ShowAttributePage(EProtoAttributeMenuPage NewPage);
	UWidget* GetPageWidget(EProtoAttributeMenuPage Page) const;
	void RefreshConditionBinding();
	void RefreshHumanBinding();
	void RefreshTalentBinding();
	void RefreshPerkBinding();
	void RefreshChallengeBinding();
};
