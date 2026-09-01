// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoEquippedWeaponDisplay.generated.h"

class AProtoPlayer;
class UProtoEquipmentComponent;
class UProtoInventoryComponent;
class UProtoWeaponData;
class UBorder;
class UProgressBar;
class UTextBlock;

UCLASS()
class PROTO_API UProtoEquippedWeaponDisplay : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|UI|EquippedWeapon")
	void SetOwningProtoPlayer(AProtoPlayer* NewOwningProtoPlayer);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|EquippedWeapon")
	void RefreshEquippedWeaponDisplay();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|EquippedWeapon")
	void SetHiddenForConversation(bool bNewHiddenForConversation);

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UBorder> EquippedWeaponDurabilityBorder;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UBorder> EquippedWeaponNameBorder;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UBorder> EquippedWeaponAmmoBorder;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProgressBar> EquippedWeaponDurabilityBar;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> EquippedWeaponNameText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> EquippedWeaponAmmoText;

	UPROPERTY(Transient)
	TObjectPtr<AProtoPlayer> OwningProtoPlayer = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<UProtoEquipmentComponent> BoundEquipmentComponent = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<UProtoInventoryComponent> BoundInventoryComponent = nullptr;

	bool bHiddenForConversation = false;

	UFUNCTION()
	void HandleEquippedWeaponChanged(UProtoWeaponData* EquippedWeaponData);

	UFUNCTION()
	void HandleCombatReadyChanged(bool bNewCombatReady);

	UFUNCTION()
	void HandleInventoryChanged();

	UFUNCTION()
	void HandleWeaponAmmoChanged(UProtoWeaponData* EquippedWeaponData, int32 ClipAmmo, int32 ReserveAmmo);

	UFUNCTION()
	void HandleWeaponConditionChanged(UProtoWeaponData* EquippedWeaponData, float Condition, float MaxCondition);

	void BindEquipmentDelegates();
	void UnbindEquipmentDelegates();
	void RefreshBorderVisibility();
	void CollapseWeaponDisplayWidgets();
};
