// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ProtoWorldItem.generated.h"

class UProtoContactableComponent;
class UProtoEventData;
class UProtoItemData;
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
	void ConfigureWorldItem(UProtoItemData* NewItemData, int32 NewQuantity, bool bNewDestroyOnContact = true, int32 NewClipAmmo = -1, float NewCondition = -1.f);

	UFUNCTION(BlueprintCallable, Category="Proto|WorldItem|Physics")
	void EnableDroppedPhysics(const FVector& DropImpulse);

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
	
protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|WorldItem|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<USphereComponent> ContactCollision;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|WorldItem|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UStaticMeshComponent> ItemMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|WorldItem|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoContactableComponent> ContactableComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|WorldItem", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoItemData> ItemData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|WorldItem", meta=(AllowPrivateAccess="true", ClampMin="1"))
	int32 Quantity = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|WorldItem", meta=(AllowPrivateAccess="true"))
	int32 ClipAmmo = INDEX_NONE;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|WorldItem", meta=(AllowPrivateAccess="true"))
	float Condition = -1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|WorldItem|Contact", meta=(AllowPrivateAccess="true"))
	FText PickupActionText = NSLOCTEXT("ProtoWorldItem", "DefaultPickupActionText", "E) Take");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|WorldItem|Contact", meta=(AllowPrivateAccess="true"))
	bool bDestroyOnContact = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|WorldItem|Events", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoEventData> EventToRecordOnPickup = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|WorldItem|Physics", meta=(AllowPrivateAccess="true"))
	bool bSimulatePhysics = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|WorldItem|Physics", meta=(AllowPrivateAccess="true"))
	bool bIgnorePawnCollisionWhileSimulating = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|WorldItem|Physics", meta=(AllowPrivateAccess="true"))
	bool bLogPhysicsState = false;

	UFUNCTION()
	void HandleContacted(UProtoContactableComponent* ContactedComponent, AActor* ContactingActor);
};
