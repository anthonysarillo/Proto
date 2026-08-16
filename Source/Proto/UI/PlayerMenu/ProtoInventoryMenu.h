// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Characters/Components/ProtoInventoryComponent.h"
#include "ProtoInventoryMenu.generated.h"

class UProtoInventoryComponent;
class UProtoEquipmentComponent;
class UProtoInventoryEntry;
class UProtoWeaponData;
class UScrollBox;

UCLASS()
class PROTO_API UProtoInventoryMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeDestruct() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Inventory")
	void SetInventoryComponent(UProtoInventoryComponent* NewInventoryComponent);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Inventory")
	void SetEquipmentComponent(UProtoEquipmentComponent* NewEquipmentComponent);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Inventory")
	void RefreshInventory();

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UScrollBox> InventoryScrollBox;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|UI|Inventory", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UProtoInventoryEntry> InventoryEntryClass;

	UPROPERTY(Transient)
	TObjectPtr<UProtoInventoryComponent> InventoryComponent;

	UPROPERTY(Transient)
	TObjectPtr<UProtoEquipmentComponent> EquipmentComponent;

	UFUNCTION()
	void HandleInventoryChanged();

	UFUNCTION()
	void HandleEquippedWeaponChanged(UProtoWeaponData* EquippedWeaponData);

	UFUNCTION()
	void HandleInventoryEntryClicked(FProtoInventoryEntry InventoryEntry);
};
