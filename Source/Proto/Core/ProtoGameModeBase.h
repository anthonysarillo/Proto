// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ProtoGameModeBase.generated.h"

/**
 * 
 */
UCLASS()
class PROTO_API AProtoGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	
};
