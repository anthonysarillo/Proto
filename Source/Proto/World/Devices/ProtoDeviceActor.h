// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Save/ProtoSaveTypes.h"
#include "ProtoDeviceActor.generated.h"

class UBoxComponent;
class UProtoAccessComponent;
class UProtoAccessData;
class UProtoContactableComponent;
class UProtoContactableData;
class UProtoDeviceData;
class USceneComponent;
class UStaticMeshComponent;

UCLASS()
class PROTO_API AProtoDeviceActor : public AActor
{
	GENERATED_BODY()

public:
	AProtoDeviceActor();
	virtual void BeginPlay() override;
	virtual void OnConstruction(const FTransform& Transform) override;

	UFUNCTION(BlueprintPure, Category="Proto|Device|Components")
	UProtoContactableComponent* GetContactableComponent() const { return ContactableComponent; }

	UFUNCTION(BlueprintPure, Category="Proto|Device|Components")
	UProtoAccessComponent* GetAccessComponent() const { return AccessComponent; }

	UFUNCTION(BlueprintPure, Category="Proto|Device")
	UProtoDeviceData* GetDeviceData() const { return DeviceData; }

	UFUNCTION(BlueprintPure, Category="Proto|Device")
	bool IsOptionUsed(FName OptionId) const;

	UFUNCTION(BlueprintCallable, Category="Proto|Device")
	void MarkOptionUsed(FName OptionId);

	UFUNCTION(BlueprintPure, Category="Proto|Device|Save")
	FName GetWorldStateId() const;

	UFUNCTION(BlueprintPure, Category="Proto|Device|Save")
	FName GetConfiguredWorldStateId() const { return WorldStateId; }

	UFUNCTION(BlueprintCallable, Category="Proto|Device|Save")
	FProtoSavedDeviceActorState MakeDeviceSaveData() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Device|Save")
	void ApplyDeviceSaveData(const FProtoSavedDeviceActorState& SaveData);

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Device|Components")
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Device|Components")
	TObjectPtr<UStaticMeshComponent> DeviceMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Device|Components")
	TObjectPtr<UBoxComponent> ContactCollision;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Device|Components")
	TObjectPtr<UProtoContactableComponent> ContactableComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Device|Components")
	TObjectPtr<UProtoAccessComponent> AccessComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Device|Data")
	TObjectPtr<UProtoDeviceData> DeviceData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Device|Contact")
	TObjectPtr<UProtoContactableData> ContactableData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Device|Access")
	TObjectPtr<UProtoAccessData> AccessData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Device|Contact")
	FText DisplayName = NSLOCTEXT("ProtoDeviceActor", "DefaultDeviceName", "Device");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Device|Contact")
	FText UseActionText = NSLOCTEXT("ProtoDeviceActor", "DefaultUseAction", "E) Use");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Device|Save")
	FName WorldStateId = NAME_None;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Device|Runtime")
	TArray<FName> UsedOptionIds;

private:
	UFUNCTION()
	void HandleContacted(UProtoContactableComponent* ContactedComponent, AActor* ContactingActor);

	void RefreshContactState();
};
