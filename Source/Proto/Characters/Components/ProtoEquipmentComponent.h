// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ProtoEquipmentComponent.generated.h"

class AProtoCharacter;
class UProtoWeaponData;
class UStaticMeshComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoEquippedWeaponChanged, UProtoWeaponData*, EquippedWeaponData);

UCLASS(ClassGroup=(Proto), meta=(BlueprintSpawnableComponent))
class PROTO_API UProtoEquipmentComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UProtoEquipmentComponent();

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category="Proto|Equipment")
	bool EquipWeapon(UProtoWeaponData* WeaponData);

	UFUNCTION(BlueprintCallable, Category="Proto|Equipment")
	void UnequipWeapon();

	UFUNCTION(BlueprintCallable, Category="Proto|Equipment")
	void SetWeaponReadyVisual(bool bReady);

	UFUNCTION(BlueprintPure, Category="Proto|Equipment")
	UProtoWeaponData* GetEquippedWeaponData() const { return EquippedWeaponData; }

	UPROPERTY(BlueprintAssignable, Category="Proto|Equipment")
	FOnProtoEquippedWeaponChanged OnEquippedWeaponChanged;

private:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Equipment", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoWeaponData> StartingWeaponData = nullptr;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Equipment", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoWeaponData> EquippedWeaponData = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<UStaticMeshComponent> WeaponVisualComponent = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<AProtoCharacter> OwningCharacter = nullptr;

	void NotifyEquippedWeaponChanged();
	void EnsureWeaponVisualComponent();
	void RefreshWeaponVisual(bool bReady);
};
