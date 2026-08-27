// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ProtoCompassMarkerActor.generated.h"

class USceneComponent;
class UProtoCompassMarkerComponent;

UCLASS()
class PROTO_API AProtoCompassMarkerActor : public AActor
{
	GENERATED_BODY()

public:
	AProtoCompassMarkerActor();

	UFUNCTION(BlueprintPure, Category="Proto|Compass")
	UProtoCompassMarkerComponent* GetCompassMarkerComponent() const { return CompassMarkerComponent; }

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Compass", meta=(AllowPrivateAccess="true"))
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Compass", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoCompassMarkerComponent> CompassMarkerComponent;
};
