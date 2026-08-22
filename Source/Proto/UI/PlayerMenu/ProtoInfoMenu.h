// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoInfoMenu.generated.h"

class UButton;
class UProtoHonorComponent;
class UProtoHonorMenu;
class UProtoLocationComponent;
class UProtoMapMenu;
class UProtoQuestComponent;
class UProtoQuestsMenu;
class UWidgetSwitcher;

UENUM()
enum class EProtoInfoMenuPage : uint8
{
	Map,
	Quests,
	Honor
};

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
	void SetHonorComponent(UProtoHonorComponent* NewHonorComponent);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Info")
	void ShowMapMenu();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Info")
	void ShowQuestsMenu();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Info")
	void ShowHonorMenu();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Info")
	void ShowLastOpenedMenu();

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> MapButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> QuestsButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> HonorButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidgetSwitcher> InfoMenuSwitcher;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoMapMenu> MapMenu;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoQuestsMenu> QuestsMenu;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoHonorMenu> HonorMenu;

	UPROPERTY(Transient)
	EProtoInfoMenuPage LastOpenedPage = EProtoInfoMenuPage::Map;

	UPROPERTY(Transient)
	bool bHasOpenedInfoMenuPage = false;

	UFUNCTION()
	void HandleMapButtonClicked();

	UFUNCTION()
	void HandleQuestsButtonClicked();

	UFUNCTION()
	void HandleHonorButtonClicked();
};
