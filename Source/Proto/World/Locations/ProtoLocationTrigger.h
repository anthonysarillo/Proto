// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ProtoLocationTrigger.generated.h"

class AProtoPlayer;
class UBoxComponent;
class UProtoCompassMarkerComponent;
class UProtoLocationData;

UCLASS()
class PROTO_API AProtoLocationTrigger : public AActor
{
	GENERATED_BODY()

public:
	AProtoLocationTrigger();

	UFUNCTION(BlueprintPure, Category="Proto|Location")
	UProtoLocationData* GetLocationData() const { return LocationData; }

	UFUNCTION(BlueprintPure, Category="Proto|Location|Components")
	UProtoCompassMarkerComponent* GetCompassMarkerComponent() const { return CompassMarkerComponent; }

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Location", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UBoxComponent> TriggerBox;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Location|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoCompassMarkerComponent> CompassMarkerComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Location", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoLocationData> LocationData;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Location", meta=(AllowPrivateAccess="true"))
	bool bTriggerOnce = false;

	UPROPERTY(Transient)
	bool bHasTriggered = false;

	UFUNCTION()
	void HandleTriggerBeginOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);

	void DiscoverLocationForPlayer(AProtoPlayer* Player);
};
