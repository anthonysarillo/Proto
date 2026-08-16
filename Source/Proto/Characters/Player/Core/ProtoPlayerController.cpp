// Sarillo Creative Co.


#include "ProtoPlayerController.h"

#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "Blueprint/UserWidget.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Kismet/GameplayStatics.h"
#include "UI/ProtoPlayerDisplay.h"

AProtoPlayerController::AProtoPlayerController()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AProtoPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	
	UEnhancedInputLocalPlayerSubsystem* InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	{
		if (IsValid(InputSubsystem))
		{
			for (UInputMappingContext* Context : ProtoContexts)
			{
				InputSubsystem->AddMappingContext(Context, 0);
			}
		}
	}
}

void AProtoPlayerController::BeginPlay()
{
	Super::BeginPlay();
	
	CreatePlayerDisplay();
}

void AProtoPlayerController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	
	TraceForContactable();
}

void AProtoPlayerController::CreatePlayerDisplay()
{
	PlayerDisplay = CreateWidget<UProtoPlayerDisplay>(this, PlayerDisplayClass);
	if (IsValid(PlayerDisplay))
	{
		PlayerDisplay->AddToViewport(5);
	}
}

void AProtoPlayerController::ShowPlayerDisplay()
{
	if (!IsValid(PlayerDisplay)) return;
	
	PlayerDisplay->SetVisibility(ESlateVisibility::Visible);
	IsPlayerDisplayVisible = true;
}

void AProtoPlayerController::HidePlayerDisplay()
{
	if (!IsValid(PlayerDisplay)) return;
	
	PlayerDisplay->SetVisibility(ESlateVisibility::Collapsed);
	IsPlayerDisplayVisible = false;
}

void AProtoPlayerController::TraceForContactable()
{
	if (!IsValid(GEngine) || !IsValid(GEngine->GameViewport)) return;
	FVector2D ViewportSize;
	GEngine->GameViewport->GetViewportSize(ViewportSize);
	const FVector2D ViewportCenter = ViewportSize / 2.f;
	FVector TraceStart;
	FVector Forward;
	if (!UGameplayStatics::DeprojectScreenToWorld(this, ViewportCenter, TraceStart, Forward)) return;
	
	AProtoPlayer* ProtoPlayer = Cast<AProtoPlayer>(GetPawn());
	if (!ProtoPlayer) return;
	
	FVector TraceEnd;

	if (IsValid(ProtoPlayer) && ProtoPlayer->bUsingFirstPersonView == false)
	{
		TraceEnd = TraceStart + Forward * ContactTraceLengthThirdPerson;
	}
	else
	{
		TraceEnd = TraceStart + Forward * ContactTraceLengthFirstPerson;
	}
	
	FHitResult Hit;
	GetWorld()->LineTraceSingleByChannel(Hit, TraceStart, TraceEnd, ContactTraceChannel);
	
	LastContactable = ThisContactable;
	ThisContactable = nullptr;
	
	AActor* HitActor = Hit.GetActor();

	if (IsValid(HitActor))
	{
		ThisContactable = HitActor;
	}
	if (!ThisContactable.IsValid())
	{
		if (IsValid(PlayerDisplay))
		{
			
		}
	}
	if (ThisContactable.IsValid())
	{
		if (ThisContactable == LastContactable)
		{
			if (IsValid(PlayerDisplay))
			{
				
			}
			return;
		}
		if (IsValid(PlayerDisplay))
		{
			
		}
	}
	if (LastContactable.IsValid())
	{
		
	}
}

bool AProtoPlayerController::ContactActor()
{
	AActor* FocusedActor = ThisContactable.Get();
	if (!IsValid(FocusedActor))
	{
		return false;
	}
	return true;
}




