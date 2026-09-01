// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Characters/Player/Components/ProtoConditionComponent.h"
#include "Characters/Player/Components/ProtoCraftingComponent.h"
#include "Characters/Player/Components/ProtoActiveEffectComponent.h"
#include "Characters/Player/Components/ProtoChallengeComponent.h"
#include "Characters/Player/Components/ProtoEventComponent.h"
#include "Characters/Player/Components/ProtoAppearanceComponent.h"
#include "Characters/Player/Components/ProtoHumanComponent.h"
#include "Characters/Player/Components/ProtoHonorComponent.h"
#include "Characters/Player/Components/ProtoLocationComponent.h"
#include "Characters/Player/Components/ProtoPerkComponent.h"
#include "Characters/Player/Components/ProtoProgressionComponent.h"
#include "Characters/Player/Components/ProtoQuestComponent.h"
#include "Characters/Player/Components/ProtoRespectComponent.h"
#include "Characters/Player/Components/ProtoTalentComponent.h"
#include "Characters/Components/ProtoEquipmentComponent.h"
#include "Characters/Components/ProtoInventoryComponent.h"
#include "GameFramework/SaveGame.h"
#include "Save/ProtoSaveTypes.h"
#include "ProtoSaveGame.generated.h"

UCLASS()
class PROTO_API UProtoSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save")
	FProtoSaveMetadata Metadata;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Time")
	FProtoSavedTimeState TimeState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Quest")
	FProtoSavedQuestState QuestState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Location")
	FProtoSavedLocationState LocationState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Appearance")
	FProtoSavedAppearanceState AppearanceState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Progression")
	FProtoSavedProgressionState ProgressionState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Condition")
	FProtoSavedConditionState ConditionState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Active Effect")
	FProtoSavedActiveEffectState ActiveEffectState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Human")
	FProtoSavedHumanState HumanState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Talent")
	FProtoSavedTalentState TalentState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Perk")
	FProtoSavedPerkState PerkState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Challenge")
	FProtoSavedChallengeState ChallengeState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Honor")
	FProtoSavedHonorState HonorState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Respect")
	FProtoSavedRespectState RespectState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Event")
	FProtoSavedEventState EventState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Crafting")
	FProtoSavedCraftingState CraftingState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Inventory")
	FProtoSavedInventoryState InventoryState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Equipment")
	FProtoSavedEquipmentState EquipmentState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|World")
	FProtoSavedWorldState WorldState;
};
