// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Characters/Components/ProtoEquipmentComponent.h"
#include "Characters/Components/ProtoInventoryComponent.h"
#include "Combat/ProtoDamageTypes.h"
#include "World/Access/ProtoAccessComponent.h"
#include "ProtoSaveTypes.generated.h"

class AProtoWorldItem;
class UProtoItemData;

UENUM(BlueprintType)
enum class EProtoSaveSlotType : uint8
{
	Manual,
	Quick,
	Auto
};

USTRUCT(BlueprintType)
struct FProtoSavedTimeState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Time")
	int32 GameDay = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Time")
	float GameHour = 8.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Time")
	float TotalGameHours = 8.f;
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
	int32 PlayerLevel = 1;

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
	FText LocationName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save")
	float PlayTimeSeconds = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save")
	int32 GameDay = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save")
	float GameHour = 8.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save")
	TSoftObjectPtr<UTexture2D> Screenshot;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save")
	FVector PlayerLocation = FVector::ZeroVector;
};

USTRUCT(BlueprintType)
struct FProtoSavedWorldItemActorState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	FName WorldStateId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	TSoftClassPtr<AProtoWorldItem> WorldItemClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	TSoftObjectPtr<UProtoItemData> ItemData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	FTransform Transform = FTransform::Identity;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World", meta=(ClampMin="1"))
	int32 Quantity = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	int32 LoadedAmmo = INDEX_NONE;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	float Condition = -1.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	bool bRuntimeSpawned = false;
};

USTRUCT(BlueprintType)
struct FProtoSavedVendorState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Vendor")
	bool bStartingStockApplied = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Vendor")
	float LastRestockTimeSeconds = -1.f;
};

USTRUCT(BlueprintType)
struct FProtoSavedContainerActorState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	FName WorldStateId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	FProtoSavedInventoryState InventoryState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	FProtoSavedAccessState AccessState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	FProtoSavedVendorState VendorState;
};

USTRUCT(BlueprintType)
struct FProtoSavedTravelDoorActorState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	FName WorldStateId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	FProtoSavedAccessState AccessState;
};

USTRUCT(BlueprintType)
struct FProtoSavedDoorActorState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	FName WorldStateId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	FProtoSavedAccessState AccessState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	bool bOpen = false;
};

USTRUCT(BlueprintType)
struct FProtoSavedDeviceActorState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	FName WorldStateId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	FProtoSavedAccessState AccessState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	TArray<FName> UsedOptionIds;
};

USTRUCT(BlueprintType)
struct FProtoSavedBodyPartState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Body")
	EProtoBodyPart BodyPart = EProtoBodyPart::None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Body")
	float Condition = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Body")
	bool bCrippled = false;
};

USTRUCT(BlueprintType)
struct FProtoSavedCharacterActorState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	FName WorldStateId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	FTransform Transform = FTransform::Identity;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	bool bDead = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	float Health = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	float MaxHealth = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	TArray<FProtoSavedBodyPartState> BodyParts;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	bool bHasHostilePlayerMemory = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	FVector LastKnownTargetLocation = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	uint8 SavedBehaviorState = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	FProtoSavedInventoryState InventoryState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	FProtoSavedEquipmentState EquipmentState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	FProtoSavedVendorState VendorState;
};

USTRUCT(BlueprintType)
struct FProtoSavedWorldState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	TArray<FName> DestroyedWorldItemIds;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	TArray<FProtoSavedWorldItemActorState> WorldItems;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	TArray<FProtoSavedContainerActorState> Containers;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	TArray<FProtoSavedTravelDoorActorState> TravelDoors;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	TArray<FProtoSavedDoorActorState> Doors;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	TArray<FProtoSavedDeviceActorState> Devices;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	TArray<FProtoSavedCharacterActorState> NonPlayers;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	TArray<FProtoSavedCharacterActorState> Creatures;
};
