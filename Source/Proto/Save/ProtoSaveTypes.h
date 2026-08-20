// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "ProtoSaveTypes.generated.h"

UENUM(BlueprintType)
enum class EProtoSaveSlotType : uint8
{
	Manual,
	Quick,
	Auto
};

USTRUCT(BlueprintType)
struct FProtoSaveMetadata
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save")
	FString CharacterId = TEXT("DefaultCharacter");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save")
	FString CharacterName = TEXT("Player");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save")
	FString SlotName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save")
	EProtoSaveSlotType SlotType = EProtoSaveSlotType::Manual;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save")
	int32 SaveIndex = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save")
	FDateTime RealSaveTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save")
	FName MapName = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save")
	FVector PlayerLocation = FVector::ZeroVector;
};
