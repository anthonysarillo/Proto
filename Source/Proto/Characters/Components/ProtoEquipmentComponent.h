// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Characters/Components/ProtoInventoryComponent.h"
#include "Components/ActorComponent.h"
#include "GameplayEffectTypes.h"
#include "ProtoEquipmentComponent.generated.h"

class AProtoCharacter;
class UProtoArmorData;
class UGameplayEffect;
class UProtoItemData;
class UProtoWeaponData;
class UStaticMeshComponent;

USTRUCT(BlueprintType)
struct FProtoSavedEquipmentState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Equipment")
	TSoftObjectPtr<UProtoWeaponData> EquippedWeaponData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Equipment")
	int32 EquippedWeaponLoadedAmmo = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Equipment")
	float EquippedWeaponCondition = -1.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Equipment")
	TSoftObjectPtr<UProtoArmorData> EquippedBodyArmorData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Equipment")
	float EquippedBodyArmorCondition = -1.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Equipment")
	TSoftObjectPtr<UProtoArmorData> EquippedHeadwearData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Equipment")
	float EquippedHeadwearCondition = -1.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Equipment")
	TSoftObjectPtr<UProtoArmorData> EquippedFullBodyArmorData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Equipment")
	float EquippedFullBodyArmorCondition = -1.f;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoEquippedWeaponChanged, UProtoWeaponData*, EquippedWeaponData);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnProtoWeaponAmmoChanged, UProtoWeaponData*, EquippedWeaponData, int32, ClipAmmo, int32, ReserveAmmo);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnProtoWeaponConditionChanged, UProtoWeaponData*, EquippedWeaponData, float, Condition, float, MaxCondition);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoEquipmentChanged);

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
	bool EquipWeaponFromInventoryEntry(const FProtoInventoryEntry& InventoryEntry);

	UFUNCTION(BlueprintCallable, Category="Proto|Equipment")
	void UnequipWeapon();

	UFUNCTION(BlueprintCallable, Category="Proto|Equipment")
	bool EquipArmor(UProtoArmorData* ArmorData);

	UFUNCTION(BlueprintCallable, Category="Proto|Equipment")
	bool EquipArmorFromInventoryEntry(const FProtoInventoryEntry& InventoryEntry);

	UFUNCTION(BlueprintCallable, Category="Proto|Equipment")
	void UnequipArmor(UProtoArmorData* ArmorData);

	UFUNCTION(BlueprintCallable, Category="Proto|Equipment")
	void SetWeaponReadyVisual(bool bReady);

	UFUNCTION(BlueprintPure, Category="Proto|Equipment")
	UProtoWeaponData* GetEquippedWeaponData() const { return EquippedWeaponData; }

	UFUNCTION(BlueprintPure, Category="Proto|Equipment")
	UProtoArmorData* GetEquippedBodyArmorData() const { return EquippedBodyArmorData; }

	UFUNCTION(BlueprintPure, Category="Proto|Equipment")
	UProtoArmorData* GetEquippedHeadwearData() const { return EquippedHeadwearData; }

	UFUNCTION(BlueprintPure, Category="Proto|Equipment")
	UProtoArmorData* GetEquippedFullBodyArmorData() const { return EquippedFullBodyArmorData; }

	UFUNCTION(BlueprintPure, Category="Proto|Equipment")
	bool IsItemEquipped(const UProtoItemData* ItemData) const;

	UFUNCTION(BlueprintPure, Category="Proto|Equipment|Ammo")
	int32 GetEquippedWeaponClipAmmo() const { return EquippedWeaponClipAmmo; }

	UFUNCTION(BlueprintPure, Category="Proto|Equipment|Ammo")
	int32 GetEquippedWeaponReserveAmmo() const;

	UFUNCTION(BlueprintPure, Category="Proto|Equipment|Ammo")
	bool CanEquippedWeaponUseAmmo() const;

	UFUNCTION(BlueprintPure, Category="Proto|Equipment|Ammo")
	bool CanFireEquippedWeapon() const;

	UFUNCTION(BlueprintPure, Category="Proto|Equipment|Condition")
	float GetEquippedWeaponCondition() const { return EquippedWeaponCondition; }

	UFUNCTION(BlueprintPure, Category="Proto|Equipment|Condition")
	float GetEquippedWeaponMaxCondition() const;

	UFUNCTION(BlueprintPure, Category="Proto|Equipment|Condition")
	float GetEquippedWeaponConditionPercent() const;

	UFUNCTION(BlueprintPure, Category="Proto|Equipment|Armor")
	float GetEquippedBodyArmorCondition() const { return EquippedBodyArmorCondition; }

	UFUNCTION(BlueprintPure, Category="Proto|Equipment|Armor")
	float GetEquippedHeadwearCondition() const { return EquippedHeadwearCondition; }

	UFUNCTION(BlueprintPure, Category="Proto|Equipment|Armor")
	float GetEquippedFullBodyArmorCondition() const { return EquippedFullBodyArmorCondition; }

	UFUNCTION(BlueprintPure, Category="Proto|Equipment|Condition")
	float GetLowestEquippedArmorConditionPercent() const;

	UFUNCTION(BlueprintPure, Category="Proto|Equipment|Armor")
	void GetEquippedArmorDefenseStats(float& OutDamageResistance, float& OutDamageThreshold) const;

	UFUNCTION(BlueprintPure, Category="Proto|Equipment|Condition")
	float GetEquippedWeaponLowConditionAlpha() const;

	UFUNCTION(BlueprintPure, Category="Proto|Equipment|Condition")
	float GetEquippedWeaponConditionPerformanceMultiplier() const;

	UFUNCTION(BlueprintPure, Category="Proto|Equipment|Condition")
	float GetEffectiveEquippedWeaponSpread() const;

	UFUNCTION(BlueprintPure, Category="Proto|Equipment|Condition")
	float GetEffectiveEquippedWeaponReloadTime() const;

	UFUNCTION(BlueprintPure, Category="Proto|Equipment|Condition")
	bool IsEquippedWeaponBroken() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Equipment|Condition")
	bool DamageEquippedWeaponCondition(float DamageAmount);

	UFUNCTION(BlueprintCallable, Category="Proto|Equipment|Condition")
	bool DamageEquippedArmorCondition(float IncomingDamage);

	UFUNCTION(BlueprintCallable, Category="Proto|Equipment|Ammo")
	bool ConsumeEquippedWeaponAmmo(int32 Quantity = 1);

	UFUNCTION(BlueprintPure, Category="Proto|Equipment|Ammo")
	bool CanReloadEquippedWeapon() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Equipment|Ammo")
	bool ReloadEquippedWeaponFromInventory();

	UFUNCTION(BlueprintCallable, Category="Proto|Equipment|Save")
	FProtoSavedEquipmentState MakeSaveData() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Equipment|Save")
	void ApplySaveData(const FProtoSavedEquipmentState& SaveData);

	UPROPERTY(BlueprintAssignable, Category="Proto|Equipment")
	FOnProtoEquippedWeaponChanged OnEquippedWeaponChanged;

	UPROPERTY(BlueprintAssignable, Category="Proto|Equipment|Ammo")
	FOnProtoWeaponAmmoChanged OnWeaponAmmoChanged;

	UPROPERTY(BlueprintAssignable, Category="Proto|Equipment|Condition")
	FOnProtoWeaponConditionChanged OnWeaponConditionChanged;

	UPROPERTY(BlueprintAssignable, Category="Proto|Equipment")
	FOnProtoEquipmentChanged OnEquipmentChanged;

private:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Equipment", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoWeaponData> StartingWeaponData = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Equipment", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoWeaponData> FallbackWeaponData = nullptr;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Equipment", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoWeaponData> EquippedWeaponData = nullptr;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Equipment|Ammo", meta=(AllowPrivateAccess="true"))
	int32 EquippedWeaponClipAmmo = 0;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Equipment|Condition", meta=(AllowPrivateAccess="true"))
	float EquippedWeaponCondition = -1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Equipment|Debug", meta=(AllowPrivateAccess="true"))
	bool bLogWeaponVisualAttachment = false;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Equipment|Armor", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoArmorData> EquippedBodyArmorData = nullptr;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Equipment|Armor|Condition", meta=(AllowPrivateAccess="true"))
	float EquippedBodyArmorCondition = -1.f;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Equipment|Armor", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoArmorData> EquippedHeadwearData = nullptr;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Equipment|Armor|Condition", meta=(AllowPrivateAccess="true"))
	float EquippedHeadwearCondition = -1.f;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Equipment|Armor", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoArmorData> EquippedFullBodyArmorData = nullptr;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Equipment|Armor|Condition", meta=(AllowPrivateAccess="true"))
	float EquippedFullBodyArmorCondition = -1.f;

	UPROPERTY(Transient)
	TObjectPtr<UStaticMeshComponent> WeaponVisualComponent = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<UStaticMeshComponent> BodyArmorVisualComponent = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<UStaticMeshComponent> HeadwearVisualComponent = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<UStaticMeshComponent> FullBodyArmorVisualComponent = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<AProtoCharacter> OwningCharacter = nullptr;

	UPROPERTY(Transient)
	TArray<FActiveGameplayEffectHandle> ActiveWeaponGameplayEffectHandles;

	UPROPERTY(Transient)
	TArray<FActiveGameplayEffectHandle> ActiveArmorGameplayEffectHandles;

	void NotifyEquippedWeaponChanged();
	void NotifyWeaponAmmoChanged();
	void NotifyWeaponConditionChanged();
	void NotifyEquipmentChanged();
	void EnsureWeaponVisualComponent();
	void RefreshWeaponVisual(bool bReady);
	void RefreshArmorVisuals();
	void RefreshArmorVisualForData(UProtoArmorData* ArmorData, TObjectPtr<UStaticMeshComponent>& ArmorVisualComponent, FName ComponentName);
	void ClearArmorVisual(UStaticMeshComponent* ArmorVisualComponent);
	void RefreshArmorAttributes();
	void ApplyEquipmentModifiers(const UProtoWeaponData* WeaponData, int32 Sign);
	void ApplyEquipmentModifiers(const UProtoArmorData* ArmorData, int32 Sign);
	void ApplyAllEquippedArmorModifiers(int32 Sign);
	void ApplyGameplayEffects(const TArray<TSubclassOf<UGameplayEffect>>& GameplayEffects, TArray<FActiveGameplayEffectHandle>& OutActiveHandles);
	void RemoveGameplayEffectHandles(TArray<FActiveGameplayEffectHandle>& ActiveHandles);
	void ApplyWeaponGameplayEffects(const UProtoWeaponData* WeaponData);
	void RemoveActiveWeaponGameplayEffects();
	void ApplyAllEquippedArmorGameplayEffects();
	void RemoveActiveArmorGameplayEffects();
	bool MeetsWeaponEquipRequirements(const UProtoWeaponData* WeaponData) const;
	void SyncEquippedArmorConditionsFromInventory();
	float GetArmorDamageResistanceMultiplier(const UProtoArmorData* ArmorData, float ArmorCondition) const;
	float GetArmorDamageThresholdMultiplier(const UProtoArmorData* ArmorData, float ArmorCondition) const;
	bool DamageArmorCondition(UProtoArmorData* ArmorData, float& ArmorCondition, float IncomingDamage);
};
