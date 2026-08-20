// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoInfoMenu.generated.h"

class UButton;
class UProtoLocationComponent;
class UProtoMapMenu;
class UProtoQuestComponent;
class UProtoQuestsMenu;
class UWidgetSwitcher;

UCLASS()
class PROTO_API UProtoInfoMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Info")
	void SetQuestComponent(UProtoQuestComponent* NewQuestComponent);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Info")
	void SetLocationComponent(UProtoLocationComponent* NewLocationComponent);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Info")
	void ShowMapMenu();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Info")
	void ShowQuestsMenu();

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> MapButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> QuestsButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidgetSwitcher> InfoMenuSwitcher;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoMapMenu> MapMenu;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoQuestsMenu> QuestsMenu;

	UFUNCTION()
	void HandleMapButtonClicked();

	UFUNCTION()
	void HandleQuestsButtonClicked();
};
