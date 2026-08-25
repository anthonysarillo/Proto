// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Core/ProtoGameModeBase.h"
#include "ProtoMainMenuGameMode.generated.h"

UCLASS()
class PROTO_API AProtoMainMenuGameMode : public AProtoGameModeBase
{
	GENERATED_BODY()

public:
	AProtoMainMenuGameMode();
	virtual void RestartPlayer(AController* NewPlayer) override;
};
