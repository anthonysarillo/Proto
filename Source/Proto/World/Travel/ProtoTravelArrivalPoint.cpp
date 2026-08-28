// Sarillo Creative Co.

#include "World/Travel/ProtoTravelArrivalPoint.h"

AProtoTravelArrivalPoint::AProtoTravelArrivalPoint(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PlayerStartTag = NAME_None;
}

void AProtoTravelArrivalPoint::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	PlayerStartTag = ArrivalTag.IsValid() ? FName(*ArrivalTag.ToString()) : NAME_None;
}
