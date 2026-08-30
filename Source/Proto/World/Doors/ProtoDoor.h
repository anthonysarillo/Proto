// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Save/ProtoSaveTypes.h"
#include "ProtoDoor.generated.h"

class UBoxComponent;
class UProtoAccessComponent;
class UProtoAccessData;
class UProtoContactableComponent;
class UProtoContactableData;
class USceneComponent;
class UStaticMeshComponent;

UENUM(BlueprintType)
enum class EProtoDoorOpenMode : uint8
{
	Rotate,
	Slide
};

UCLASS()
class PROTO_API AProtoDoor : public AActor
{
	GENERATED_BODY()

public:
	AProtoDoor();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UFUNCTION(BlueprintPure, Category="Proto|Door|Components")
	UStaticMeshComponent* GetDoorMesh() const { return DoorMesh; }

	UFUNCTION(BlueprintPure, Category="Proto|Door|Components")
	USceneComponent* GetDoorHinge() const { return DoorHinge; }

	UFUNCTION(BlueprintPure, Category="Proto|Door|Components")
	UProtoContactableComponent* GetContactableComponent() const { return ContactableComponent; }

	UFUNCTION(BlueprintPure, Category="Proto|Door|Components")
	UProtoAccessComponent* GetAccessComponent() const { return AccessComponent; }

	UFUNCTION(BlueprintPure, Category="Proto|Door")
	bool IsOpen() const { return bOpen; }

	UFUNCTION(BlueprintCallable, Category="Proto|Door")
	void SetOpen(bool bNewOpen, bool bInstant = false);

	UFUNCTION(BlueprintCallable, Category="Proto|Door")
	void ToggleOpen();

	UFUNCTION(BlueprintPure, Category="Proto|Door|Save")
	FName GetWorldStateId() const;

	UFUNCTION(BlueprintPure, Category="Proto|Door|Save")
	FName GetConfiguredWorldStateId() const { return WorldStateId; }

	UFUNCTION(BlueprintCallable, Category="Proto|Door|Save")
	FProtoSavedDoorActorState MakeDoorSaveData() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Door|Save")
	void ApplyDoorSaveData(const FProtoSavedDoorActorState& SaveData);

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Door|Components")
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Door|Components")
	TObjectPtr<USceneComponent> DoorHinge;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Door|Components")
	TObjectPtr<UStaticMeshComponent> DoorMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Door|Components")
	TObjectPtr<UBoxComponent> ContactCollision;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Door|Components")
	TObjectPtr<UProtoContactableComponent> ContactableComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Door|Components")
	TObjectPtr<UProtoAccessComponent> AccessComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Door|Contact")
	FText DisplayName = NSLOCTEXT("ProtoDoor", "DefaultDoorName", "Door");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Door|Contact")
	FText OpenActionText = NSLOCTEXT("ProtoDoor", "DefaultOpenActionText", "E) Open");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Door|Contact")
	FText CloseActionText = NSLOCTEXT("ProtoDoor", "DefaultCloseActionText", "E) Close");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Door|Contact")
	TObjectPtr<UProtoContactableData> ContactableData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Door|Access")
	TObjectPtr<UProtoAccessData> AccessData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Door|Motion")
	EProtoDoorOpenMode OpenMode = EProtoDoorOpenMode::Rotate;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Door|Motion")
	bool bStartsOpen = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Door|Motion")
	bool bCanClose = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Door|Motion", meta=(EditCondition="OpenMode==EProtoDoorOpenMode::Rotate"))
	float OpenYawDegrees = 90.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Door|Motion", meta=(EditCondition="OpenMode==EProtoDoorOpenMode::Slide"))
	FVector SlideOpenOffset = FVector(0.f, 120.f, 0.f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Door|Motion", meta=(ClampMin="0.01"))
	float OpenCloseSpeed = 6.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Door|Save")
	FName WorldStateId = NAME_None;

private:
	UPROPERTY(Transient)
	bool bOpen = false;

	UPROPERTY(Transient)
	float CurrentOpenAlpha = 0.f;

	UPROPERTY(Transient)
	float TargetOpenAlpha = 0.f;

	UPROPERTY(Transient)
	FRotator ClosedHingeRotation = FRotator::ZeroRotator;

	UPROPERTY(Transient)
	FVector ClosedMeshLocation = FVector::ZeroVector;

	UFUNCTION()
	void HandleContacted(UProtoContactableComponent* ContactedComponent, AActor* ContactingActor);

	void RefreshContactState();
	void ApplyDoorMotion(float OpenAlpha);
	bool CanUseDoor(AActor* ContactingActor);
};
