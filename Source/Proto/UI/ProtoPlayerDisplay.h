// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoPlayerDisplay.generated.h"

class UTextBlock;
class UWidget;
class UWidgetSwitcher;

UCLASS()
class PROTO_API UProtoPlayerDisplay : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|UI|Contact")
	void ShowContactPrompt(const FText& ActionText, const FText& DisplayName, const FText& DetailText);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Contact")
	void HideContactPrompt();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Contact")
	void ShowCombatPrompt(const FText& CombatText);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Contact")
	void HideContactSwitcher();

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidgetSwitcher> ContactSwitcher;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidget> ContactPromptWidget;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ContactActionText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ContactDisplayNameText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ContactDetailText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidget> CombatPromptWidget;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> CombatPromptText;
};
