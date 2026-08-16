// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoPlayerMenu.generated.h"

class AProtoCharacter;
class UButton;
class UProtoEquipmentComponent;
class UProtoInventoryComponent;
class UProtoInventoryMenu;
class UProtoStatHeader;
class UWidget;
class UWidgetSwitcher;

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
	void ShowInventoryMenu();

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoStatHeader> StatHeader;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidgetSwitcher> PlayerMenuSwitcher;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoInventoryMenu> InventoryMenu;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidget> InventoryMenuWidget;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> InventoryButton;

	UPROPERTY(Transient)
	TObjectPtr<AProtoCharacter> OwningCharacter;

	UPROPERTY(Transient)
	TObjectPtr<UProtoInventoryComponent> InventoryComponent;

	UPROPERTY(Transient)
	TObjectPtr<UProtoEquipmentComponent> EquipmentComponent;

	UFUNCTION()
	void HandleInventoryButtonClicked();

	UFUNCTION()
	void HandleBackpackChanged(float Backpack, float BackpackMax);

	void BindInventoryComponent(UProtoInventoryComponent* NewInventoryComponent);
	void BindEquipmentComponent(UProtoEquipmentComponent* NewEquipmentComponent);
	void RefreshStatHeader();
};
