// Sarillo Creative Co.

#include "World/CharacterCreation/ProtoCharacterCreationStageActor.h"

#include "Camera/CameraComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SceneComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/ConstructorHelpers.h"

AProtoCharacterCreationStageActor::AProtoCharacterCreationStageActor()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>("SceneRoot");
	SetRootComponent(SceneRoot);

	StageCamera = CreateDefaultSubobject<UCameraComponent>("StageCamera");
	StageCamera->SetupAttachment(SceneRoot);
	StageCamera->SetRelativeLocation(FVector(-420.f, 0.f, 135.f));
	StageCamera->SetRelativeRotation(FRotator(-2.f, 0.f, 0.f));
	StageCamera->SetFieldOfView(45.f);

	KeyLight = CreateDefaultSubobject<UDirectionalLightComponent>("KeyLight");
	KeyLight->SetupAttachment(SceneRoot);
	KeyLight->SetRelativeRotation(FRotator(-35.f, -35.f, 0.f));
	KeyLight->SetIntensity(6.f);

	SkyLight = CreateDefaultSubobject<USkyLightComponent>("SkyLight");
	SkyLight->SetupAttachment(SceneRoot);
	SkyLight->SetIntensity(1.f);

	FloorMesh = CreateDefaultSubobject<UStaticMeshComponent>("FloorMesh");
	FloorMesh->SetupAttachment(SceneRoot);
	FloorMesh->SetRelativeLocation(FVector(0.f, 0.f, -2.f));
	FloorMesh->SetRelativeScale3D(FVector(8.f, 8.f, 1.f));
	FloorMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	FloorMesh->SetCollisionProfileName(TEXT("BlockAll"));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> PlaneMesh(TEXT("/Engine/BasicShapes/Plane.Plane"));
	if (PlaneMesh.Succeeded())
	{
		FloorMesh->SetStaticMesh(PlaneMesh.Object);
	}
}

void AProtoCharacterCreationStageActor::BeginPlay()
{
	Super::BeginPlay();

	if (bActivateCameraOnBeginPlay)
	{
		ActivateStageCamera();
	}
}

void AProtoCharacterCreationStageActor::ActivateStageCamera()
{
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(this, 0);
	if (!IsValid(PlayerController))
	{
		return;
	}

	PlayerController->SetViewTargetWithBlend(this, CameraBlendTime);
}
