// Sarillo Creative Co.


#include "ProtoNonPlayerController.h"


// Sets default values
AProtoNonPlayerController::AProtoNonPlayerController()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AProtoNonPlayerController::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AProtoNonPlayerController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

