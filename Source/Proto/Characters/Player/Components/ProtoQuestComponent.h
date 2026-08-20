// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "Data/Quests/ProtoQuestData.h"
#include "ProtoQuestComponent.generated.h"

class UProtoQuestData;

UENUM(BlueprintType)
enum class EProtoQuestRuntimeStatus : uint8
{
	Inactive,
	Active,
	Completed,
	Failed
};

USTRUCT(BlueprintType)
struct FProtoActiveQuest
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Quest")
	TObjectPtr<UProtoQuestData> QuestData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Quest")
	int32 CurrentStageNumber = INDEX_NONE;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Quest")
	EProtoQuestRuntimeStatus Status = EProtoQuestRuntimeStatus::Inactive;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FProtoQuestListChanged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FProtoCurrentQuestChanged, UProtoQuestData*, CurrentQuestData);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class PROTO_API UProtoQuestComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UProtoQuestComponent();

	UFUNCTION(BlueprintCallable, Category="Proto|Quest")
	bool StartQuest(UProtoQuestData* QuestData);

	UFUNCTION(BlueprintCallable, Category="Proto|Quest")
	bool CompleteQuest(UProtoQuestData* QuestData);

	UFUNCTION(BlueprintCallable, Category="Proto|Quest")
	bool FailQuest(UProtoQuestData* QuestData);

	UFUNCTION(BlueprintCallable, Category="Proto|Quest")
	bool AdvanceQuestByEvent(FGameplayTag QuestEventTag);

	UFUNCTION(BlueprintCallable, Category="Proto|Quest")
	bool AdvanceSpecificQuestByEvent(UProtoQuestData* QuestData, FGameplayTag QuestEventTag);

	UFUNCTION(BlueprintPure, Category="Proto|Quest")
	TArray<FProtoActiveQuest> GetQuests() const { return Quests; }

	UFUNCTION(BlueprintPure, Category="Proto|Quest")
	bool IsQuestActive(UProtoQuestData* QuestData) const;

	UFUNCTION(BlueprintCallable, Category="Proto|Quest")
	bool SetCurrentQuest(UProtoQuestData* NewCurrentQuestData);

	UFUNCTION(BlueprintPure, Category="Proto|Quest")
	UProtoQuestData* GetCurrentQuestData() const { return CurrentQuestData; }

	UFUNCTION(BlueprintPure, Category="Proto|Quest")
	FProtoActiveQuest GetCurrentQuest() const;

	UPROPERTY(BlueprintAssignable, Category="Proto|Quest")
	FProtoQuestListChanged OnQuestsChanged;

	UPROPERTY(BlueprintAssignable, Category="Proto|Quest")
	FProtoCurrentQuestChanged OnCurrentQuestChanged;

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Quest", meta=(AllowPrivateAccess="true"))
	TArray<TObjectPtr<UProtoQuestData>> StartingQuests;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Quest", meta=(AllowPrivateAccess="true"))
	TArray<FProtoActiveQuest> Quests;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Quest", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoQuestData> CurrentQuestData = nullptr;

	virtual void BeginPlay() override;

	FProtoActiveQuest* FindQuest(UProtoQuestData* QuestData);
	const FProtoActiveQuest* FindQuest(UProtoQuestData* QuestData) const;
	void SetCurrentQuestInternal(UProtoQuestData* NewCurrentQuestData);
	void RefreshCurrentQuestAfterStatusChange(UProtoQuestData* ChangedQuestData);
	UProtoQuestData* FindFirstActiveQuestData() const;
	void QueueQuestStartedPopup(UProtoQuestData* QuestData, const FProtoQuestStage* FirstStage) const;
	void QueueQuestAdvancedPopup(UProtoQuestData* QuestData, const FProtoQuestStage& CompletedStage, const FProtoQuestStage* NextStage) const;
	void QueueQuestFinishedPopup(UProtoQuestData* QuestData, const FProtoQuestStage& FinalStage) const;
	void QueueQuestFailedPopup(UProtoQuestData* QuestData, const FProtoQuestStage* FailedStage) const;
};

