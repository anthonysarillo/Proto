// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "ProtoEventComponent.generated.h"

class UProtoEventData;
class UProtoChallengeComponent;
class UProtoHonorComponent;
class UProtoLocationData;
class UProtoPerkComponent;
class UProtoProgressionComponent;
class UProtoRespectComponent;

USTRUCT(BlueprintType)
struct FProtoRecordedEvent
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Event")
	TObjectPtr<UProtoEventData> EventData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Event")
	FName EventId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Event")
	FGameplayTag EventTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Event")
	FText EventName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Event")
	FDateTime RealTime;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Event")
	float WorldTimeSeconds = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Event")
	int32 GameDay = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Event")
	float GameHour = 8.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Event")
	FName MapName = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Event")
	TObjectPtr<UProtoLocationData> LocationData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Event")
	FVector EventLocation = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Event")
	FName InstigatorName = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Event")
	FName TargetName = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Event")
	int32 RespectDelta = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Event")
	int32 ExperienceGained = 0;
};

USTRUCT(BlueprintType)
struct FProtoSavedRecordedEvent
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Event")
	TSoftObjectPtr<UProtoEventData> EventData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Event")
	FName EventId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Event")
	FGameplayTag EventTag;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Event")
	FText EventName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Event")
	FDateTime RealTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Event")
	float WorldTimeSeconds = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Event")
	int32 GameDay = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Event")
	float GameHour = 8.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Event")
	FName MapName = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Event")
	TSoftObjectPtr<UProtoLocationData> LocationData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Event")
	FVector EventLocation = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Event")
	FName InstigatorName = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Event")
	FName TargetName = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Event")
	int32 RespectDelta = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Event")
	int32 ExperienceGained = 0;
};

USTRUCT(BlueprintType)
struct FProtoSavedEventState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Event")
	TArray<FProtoSavedRecordedEvent> RecordedEvents;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoEventRecorded, const FProtoRecordedEvent&, RecordedEvent);

UCLASS(ClassGroup=(Proto), meta=(BlueprintSpawnableComponent))
class PROTO_API UProtoEventComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UProtoEventComponent();

	UPROPERTY(BlueprintAssignable, Category="Proto|Event")
	FOnProtoEventRecorded OnEventRecorded;

	UFUNCTION(BlueprintCallable, Category="Proto|Event")
	void InitializeEventDependencies(
		UProtoHonorComponent* NewHonorComponent,
		UProtoRespectComponent* NewRespectComponent,
		UProtoProgressionComponent* NewProgressionComponent,
		UProtoPerkComponent* NewPerkComponent,
		UProtoChallengeComponent* NewChallengeComponent);

	UFUNCTION(BlueprintCallable, Category="Proto|Event")
	bool RecordEvent(UProtoEventData* EventData, AActor* InstigatorActor = nullptr, AActor* TargetActor = nullptr, UProtoLocationData* LocationData = nullptr);

	UFUNCTION(BlueprintPure, Category="Proto|Event")
	const TArray<FProtoRecordedEvent>& GetRecordedEvents() const { return RecordedEvents; }

	UFUNCTION(BlueprintPure, Category="Proto|Event")
	bool HasRecordedEvent(const UProtoEventData* EventData) const;

	UFUNCTION(BlueprintPure, Category="Proto|Event")
	bool HasRecordedEventForTarget(const UProtoEventData* EventData, AActor* TargetActor) const;

	UFUNCTION(BlueprintCallable, Category="Proto|Event")
	FProtoSavedEventState MakeSaveData() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Event")
	void ApplySaveData(const FProtoSavedEventState& SaveData);

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Event", meta=(AllowPrivateAccess="true", ClampMin="0"))
	int32 MaxRecordedEvents = 250;

	UPROPERTY(Transient)
	TArray<FProtoRecordedEvent> RecordedEvents;

	UPROPERTY(Transient)
	TObjectPtr<UProtoHonorComponent> HonorComponent;

	UPROPERTY(Transient)
	TObjectPtr<UProtoRespectComponent> RespectComponent;

	UPROPERTY(Transient)
	TObjectPtr<UProtoProgressionComponent> ProgressionComponent;

	UPROPERTY(Transient)
	TObjectPtr<UProtoPerkComponent> PerkComponent;

	UPROPERTY(Transient)
	TObjectPtr<UProtoChallengeComponent> ChallengeComponent;

	void ApplyEventConsequences(const UProtoEventData* EventData) const;
	void AdvanceQuestsForEvent(const UProtoEventData* EventData) const;
	FProtoRecordedEvent MakeRecordedEvent(UProtoEventData* EventData, AActor* InstigatorActor, AActor* TargetActor, UProtoLocationData* LocationData) const;
	void TrimRecordedEvents();
	void QueueGameplayPopupMessage(const FText& Message) const;
	void ShowExperiencePopup(int32 ExperienceGained, int32 PreviousPlayerLevel, int32 PreviousExperience, int32 PreviousExperienceRequiredForCurrentLevel, int32 PreviousExperienceRequiredForNextLevel) const;
	static FName GetActorEventName(const AActor* Actor);
	static FName GetWorldMapName(const UWorld* World);
};
