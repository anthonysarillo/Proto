// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoPlayerMenu.generated.h"

class AProtoCharacter;
class UButton;
class UProtoEquipmentComponent;
class UProtoAttributeMenu;
class UProtoInfoMenu;
class UProtoInventoryComponent;
class UProtoInventoryMenu;
class UProtoLocationComponent;
class UProtoQuestComponent;
class UProtoStatHeader;
class UWidgetSwitcher;

UENUM()
enum class EProtoPlayerMenuPage : uint8
{
	Attribute,
	Inventory,
	Info
};

UCLASS()
class PROTO_API UProtoPlayerMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;
	virtual void NativeDestruct() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|PlayerMenu")
	void SetOwningProtoCharacter(AProtoCharacter* NewOwningCharacter);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|PlayerMenu")
	void ShowAttributeMenu();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|PlayerMenu")
	void ShowInventoryMenu();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|PlayerMenu")
	void ShowInfoMenu();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|PlayerMenu")
	void ShowAttributeTalentsMenu();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|PlayerMenu")
	void ShowAttributePerksMenu();

private:
	void DisableButtonKeyboardFocus() const;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoStatHeader> StatHeader;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidgetSwitcher> PlayerMenuSwitcher;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoAttributeMenu> AttributeMenu;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoInventoryMenu> InventoryMenu;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoInfoMenu> InfoMenu;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> AttributeButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> InventoryButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> InfoButton;

	UPROPERTY(Transient)
	TObjectPtr<AProtoCharacter> OwningCharacter;

	UPROPERTY(Transient)
	TObjectPtr<UProtoInventoryComponent> InventoryComponent;

	UPROPERTY(Transient)
	TObjectPtr<UProtoEquipmentComponent> EquipmentComponent;

	UPROPERTY(Transient)
	TObjectPtr<UProtoQuestComponent> QuestComponent;

	UPROPERTY(Transient)
	TObjectPtr<UProtoLocationComponent> LocationComponent;

	UPROPERTY(Transient)
	EProtoPlayerMenuPage LastOpenedPage = EProtoPlayerMenuPage::Attribute;

	UPROPERTY(Transient)
	bool bHasOpenedPlayerMenuPage = false;

	UFUNCTION()
	void HandleAttributeButtonClicked();

	UFUNCTION()
	void HandleInventoryButtonClicked();

	UFUNCTION()
	void HandleInfoButtonClicked();

	UFUNCTION()
	void HandleBackpackChanged(float Backpack, float BackpackMax);

	UFUNCTION()
	void HandleCurrencyChanged(int32 Currency);

	void BindInventoryComponent(UProtoInventoryComponent* NewInventoryComponent);
	void BindEquipmentComponent(UProtoEquipmentComponent* NewEquipmentComponent);
	void BindQuestComponent(UProtoQuestComponent* NewQuestComponent);
	void BindLocationComponent(UProtoLocationComponent* NewLocationComponent);
	void RefreshStatHeader();
};
