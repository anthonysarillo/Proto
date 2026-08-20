// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "Save/ProtoSaveTypes.h"
#include "ProtoSaveCatalog.generated.h"

UCLASS()
class PROTO_API UProtoSaveCatalog : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save")
	TArray<FProtoSaveMetadata> KnownSaves;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save")
	TMap<FString, int32> NextAutoSaveIndexByCharacter;
};
