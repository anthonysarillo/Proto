// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayTagContainer.h"
#include "ProtoQuestEventTrigger.generated.h"

class AProtoPlayer;
class UBoxComponent;
class UProtoCompassMarkerComponent;
class UProtoQuestData;

UCLASS()
class PROTO_API AProtoQuestEventTrigger : public AActor
{
	GENERATED_BODY()

public:
	AProtoQuestEventTrigger();

	UFUNCTION(BlueprintPure, Category="Proto|Quest")
	UProtoQuestData* GetQuestToStart() const { return QuestToStart; }

	UFUNCTION(BlueprintPure, Category="Proto|Quest")
	UProtoQuestData* GetQuestToAdvance() const { return QuestToAdvance; }

	UFUNCTION(BlueprintPure, Category="Proto|Quest")
	FGameplayTag GetQuestEventTag() const { return QuestEventTag; }

	UFUNCTION(BlueprintPure, Category="Proto|Quest")
	bool HasTriggered() const { return bHasTriggered; }

	UFUNCTION(BlueprintPure, Category="Proto|Quest|Components")
	UProtoCompassMarkerComponent* GetCompassMarkerComponent() const { return CompassMarkerComponent; }

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Quest|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Quest|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UBoxComponent> TriggerBox;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Quest|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoCompassMarkerComponent> CompassMarkerComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Quest", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoQuestData> QuestToStart;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Quest", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoQuestData> QuestToAdvance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Quest", meta=(AllowPrivateAccess="true"))
	FGameplayTag QuestEventTag;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Quest", meta=(AllowPrivateAccess="true"))
	bool bTriggerOnce = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Quest", meta=(AllowPrivateAccess="true"))
	bool bAdvanceIfPlayerAlreadyOverlapping = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Quest", meta=(AllowPrivateAccess="true", ClampMin="0.05"))
	float AlreadyOverlappingCheckRate = 0.25f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Quest", meta=(AllowPrivateAccess="true"))
	bool bHasTriggered = false;

	UFUNCTION()
	void HandleTriggerBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	void HandleAlreadyOverlappingCheck();
	bool TryRunQuestTrigger(AProtoPlayer* Player);

	FTimerHandle AlreadyOverlappingTimerHandle;
};
