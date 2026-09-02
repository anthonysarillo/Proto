// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayTagContainer.h"
#include "Save/ProtoSaveTypes.h"
#include "ProtoWorldItem.generated.h"

class UProtoContactableComponent;
class UProtoCompassMarkerComponent;
class UProtoCrimeData;
class UProtoEventData;
class UProtoItemData;
class UProtoTribeData;
class USphereComponent;
class UStaticMeshComponent;

UCLASS()
class PROTO_API AProtoWorldItem : public AActor
{
	GENERATED_BODY()

public:
	AProtoWorldItem();

	virtual void OnConstruction(const FTransform& Transform) override;
	
	UFUNCTION(BlueprintCallable, Category="Proto|WorldItem")
	void ApplyItemData();

	UFUNCTION(BlueprintCallable, Category="Proto|WorldItem")
	void ConfigureWorldItem(UProtoItemData* NewItemData, int32 NewQuantity, bool bNewDestroyOnContact = true, int32 NewLoadedAmmo = -1, float NewCondition = -1.f);

	UFUNCTION(BlueprintCallable, Category="Proto|WorldItem|Physics")
	void EnableDroppedPhysics(const FVector& DropImpulse);

	UFUNCTION(BlueprintCallable, Category="Proto|WorldItem|Physics")
	void LaunchPhysics(const FVector& LaunchVelocity);

	UFUNCTION(BlueprintCallable, Category="Proto|WorldItem|Contact")
	void SuppressContactForSeconds(float SuppressionSeconds);

	UFUNCTION(BlueprintCallable, Category="Proto|WorldItem|Physics")
	void ApplyWorldItemPhysics(const FVector& OptionalImpulse);

	UFUNCTION(BlueprintPure, Category="Proto|WorldItem")
	UProtoItemData* GetItemData() const { return ItemData; }

	UFUNCTION(BlueprintPure, Category="Proto|WorldItem")
	int32 GetQuantity() const { return Quantity; }

	UFUNCTION(BlueprintPure, Category="Proto|WorldItem")
	int32 GetClipAmmo() const { return ClipAmmo; }

	UFUNCTION(BlueprintPure, Category="Proto|WorldItem")
	float GetCondition() const { return Condition; }

	UFUNCTION(BlueprintPure, Category="Proto|WorldItem|Events")
	UProtoEventData* GetEventToRecordOnPickup() const { return EventToRecordOnPickup; }

	UFUNCTION(BlueprintPure, Category="Proto|WorldItem|Components")
	UProtoCompassMarkerComponent* GetCompassMarkerComponent() const { return CompassMarkerComponent; }

	UFUNCTION(BlueprintPure, Category="Proto|WorldItem|Save")
	FName GetWorldStateId() const;

	UFUNCTION(BlueprintPure, Category="Proto|WorldItem|Save")
	FName GetConfiguredWorldStateId() const { return WorldStateId; }

	UFUNCTION(BlueprintPure, Category="Proto|WorldItem|Save")
	bool IsRuntimeSpawnedWorldItem() const { return bRuntimeSpawnedWorldItem; }

	UFUNCTION(BlueprintCallable, Category="Proto|WorldItem|Save")
	FProtoSavedWorldItemActorState MakeWorldItemSaveData() const;

	UFUNCTION(BlueprintCallable, Category="Proto|WorldItem|Save")
	void ApplyWorldItemSaveData(const FProtoSavedWorldItemActorState& SaveData);
	
protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|WorldItem|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<USphereComponent> ContactCollision;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|WorldItem|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UStaticMeshComponent> ItemMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|WorldItem|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoContactableComponent> ContactableComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|WorldItem|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoCompassMarkerComponent> CompassMarkerComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|WorldItem", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoItemData> ItemData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|WorldItem", meta=(AllowPrivateAccess="true", ClampMin="1"))
	int32 Quantity = 1;

	UPROPERTY(Transient)
	int32 ClipAmmo = INDEX_NONE;

	UPROPERTY(Transient)
	float Condition = -1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|WorldItem|Contact", meta=(AllowPrivateAccess="true"))
	FText PickupActionText = NSLOCTEXT("ProtoWorldItem", "DefaultPickupActionText", "E) Take");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|WorldItem|Contact", meta=(AllowPrivateAccess="true"))
	bool bDestroyOnContact = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|WorldItem|Contact", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float ThrownContactSuppressionSeconds = 0.5f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|WorldItem|Events", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoEventData> EventToRecordOnPickup = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|WorldItem|Ownership", meta=(AllowPrivateAccess="true"))
	bool bOwned = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|WorldItem|Ownership", meta=(AllowPrivateAccess="true", EditCondition="bOwned"))
	FGameplayTag OwnerTribe;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|WorldItem|Ownership", meta=(AllowPrivateAccess="true", EditCondition="bOwned"))
	TObjectPtr<UProtoTribeData> OwnerTribeData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|WorldItem|Ownership", meta=(AllowPrivateAccess="true", EditCondition="bOwned"))
	FText IllegalPickupActionText = NSLOCTEXT("ProtoWorldItem", "DefaultIllegalPickupActionText", "E) Steal");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|WorldItem|Ownership", meta=(AllowPrivateAccess="true", EditCondition="bOwned"))
	FText IllegalPromptDetailText = NSLOCTEXT("ProtoWorldItem", "DefaultIllegalPromptDetailText", "Owned");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|WorldItem|Crime", meta=(AllowPrivateAccess="true", EditCondition="bOwned"))
	TObjectPtr<UProtoCrimeData> CrimeData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|WorldItem|Crime", meta=(AllowPrivateAccess="true", EditCondition="bOwned"))
	TObjectPtr<UProtoEventData> EventToRecordOnIllegalPickup = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|WorldItem|Crime", meta=(AllowPrivateAccess="true", EditCondition="bOwned"))
	TObjectPtr<UProtoEventData> WitnessedCrimeEvent = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|WorldItem|Crime", meta=(AllowPrivateAccess="true", EditCondition="bOwned"))
	TObjectPtr<UProtoEventData> UnwitnessedCrimeEvent = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|WorldItem|Crime", meta=(AllowPrivateAccess="true", EditCondition="bOwned", ClampMin="0"))
	float CrimeWitnessRadius = 1600.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|WorldItem|Crime", meta=(AllowPrivateAccess="true", EditCondition="bOwned"))
	bool bCrimeRequiresLineOfSight = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|WorldItem|Crime", meta=(AllowPrivateAccess="true", EditCondition="bOwned"))
	bool bAlertWitnessesOnCrime = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|WorldItem|Physics", meta=(AllowPrivateAccess="true"))
	bool bSimulatePhysics = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|WorldItem|Physics", meta=(AllowPrivateAccess="true"))
	bool bIgnorePawnCollisionWhileSimulating = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|WorldItem|Physics", meta=(AllowPrivateAccess="true"))
	bool bLogPhysicsState = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|WorldItem|Save", meta=(AllowPrivateAccess="true"))
	FName WorldStateId = NAME_None;

	UPROPERTY(Transient)
	bool bRuntimeSpawnedWorldItem = false;

	UPROPERTY(Transient)
	bool bContactTemporarilySuppressed = false;

	UPROPERTY(Transient)
	FTimerHandle ContactSuppressionTimerHandle;

	UFUNCTION()
	void HandleContacted(UProtoContactableComponent* ContactedComponent, AActor* ContactingActor);

	void ApplyWorldItemPhysicsInternal(const FVector& OptionalImpulse, const FVector& OptionalLaunchVelocity);
	void SetContactTemporarilySuppressed(bool bNewContactTemporarilySuppressed);
	void ClearContactSuppression();
};
