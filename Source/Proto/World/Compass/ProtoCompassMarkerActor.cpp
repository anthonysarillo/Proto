// Sarillo Creative Co.


#include "ProtoCompassMarkerActor.h"

#include "Components/SceneComponent.h"
#include "World/Compass/ProtoCompassMarkerComponent.h"

AProtoCompassMarkerActor::AProtoCompassMarkerActor()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>("SceneRoot");
	SetRootComponent(SceneRoot);

	CompassMarkerComponent = CreateDefaultSubobject<UProtoCompassMarkerComponent>("CompassMarkerComponent");
}
