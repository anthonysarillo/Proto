// Sarillo Creative Co.

#include "Core/ProtoMainMenuGameMode.h"

#include "Characters/Player/Core/ProtoPlayerController.h"

AProtoMainMenuGameMode::AProtoMainMenuGameMode()
{
	PlayerControllerClass = AProtoPlayerController::StaticClass();
	DefaultPawnClass = nullptr;
	bStartPlayersAsSpectators = true;
}

void AProtoMainMenuGameMode::RestartPlayer(AController* NewPlayer)
{
	// Main menu maps use cameras/stage actors, not the gameplay pawn.
}
