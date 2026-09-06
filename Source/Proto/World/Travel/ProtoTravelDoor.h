// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayTagContainer.h"
#include "Save/ProtoSaveTypes.h"
#include "ProtoTravelDoor.generated.h"

class UBoxComponent;
class UProtoAccessComponent;
class UProtoAccessData;
class UProtoContactableComponent;
class UProtoContactableData;
class UProtoEventData;
class USceneComponent;
class UStaticMeshComponent;

UCLASS()
class PROTO_API AProtoTravelDoor : public AActor
{
	GENERATED_BODY()

public:
	AProtoTravelDoor();
	virtual void BeginPlay() override;
	virtual void OnConstruction(const FTransform& Transform) override;

	UFUNCTION(BlueprintPure, Category="Proto|TravelDoor|Components")
	UProtoAccessComponent* GetAccessComponent() const { return AccessComponent; }

	UFUNCTION(BlueprintPure, Category="Proto|TravelDoor|Components")
	UProtoContactableComponent* GetContactableComponent() const { return ContactableComponent; }

	UFUNCTION(BlueprintPure, Category="Proto|TravelDoor|Travel")
	FName GetDestinationMapName() const { return DestinationMapName; }

	UFUNCTION(BlueprintPure, Category="Proto|TravelDoor|Save")
	FName GetWorldStateId() const;

	UFUNCTION(BlueprintPure, Category="Proto|TravelDoor|Save")
	FName GetConfiguredWorldStateId() const { return WorldStateId; }

	UFUNCTION(BlueprintCallable, Category="Proto|TravelDoor|Save")
	FProtoSavedTravelDoorActorState MakeTravelDoorSaveData() const;

	UFUNCTION(BlueprintCallable, Category="Proto|TravelDoor|Save")
	void ApplyTravelDoorSaveData(const FProtoSavedTravelDoorActorState& SaveData);

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|TravelDoor|Components")
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|TravelDoor|Components")
	TObjectPtr<UStaticMeshComponent> DoorMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|TravelDoor|Components")
	TObjectPtr<UBoxComponent> ContactCollision;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|TravelDoor|Components")
	TObjectPtr<UProtoContactableComponent> ContactableComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|TravelDoor|Components")
	TObjectPtr<UProtoAccessComponent> AccessComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|TravelDoor|Contact")
	FText DisplayName = NSLOCTEXT("ProtoTravelDoor", "DefaultTravelDoorName", "Door");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|TravelDoor|Contact")
	FText OpenActionText = NSLOCTEXT("ProtoTravelDoor", "DefaultOpenActionText", "E) Open");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|TravelDoor|Contact")
	TObjectPtr<UProtoContactableData> ContactableData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|TravelDoor|Access")
	TObjectPtr<UProtoAccessData> AccessData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|TravelDoor|Travel")
	FName DestinationMapName = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|TravelDoor|Travel")
	FGameplayTag DestinationArrivalTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|TravelDoor|Travel")
	bool bAutoSaveBeforeTravel = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|TravelDoor|Events")
	TObjectPtr<UProtoEventData> EventToRecordOnTravel = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|TravelDoor|Save")
	FName WorldStateId = NAME_None;

private:
	UFUNCTION()
	void HandleContacted(UProtoContactableComponent* ContactedComponent, AActor* ContactingActor);

	void RefreshContactState();
	bool Travel(AActor* ContactingActor);
};
