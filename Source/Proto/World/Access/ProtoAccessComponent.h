// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "Types/ProtoCheckTypes.h"
#include "ProtoAccessComponent.generated.h"

class UProtoAccessData;
class UProtoItemData;
class UProtoTalentData;
struct FProtoCheckRoute;

USTRUCT(BlueprintType)
struct FProtoAccessResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="Proto|Access")
	bool bAllowed = true;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Access")
	bool bIllegal = false;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Access")
	bool bUnlockedByKey = false;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Access")
	bool bCanAttemptLock = false;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Access")
	FText Message;
};

USTRUCT(BlueprintType)
struct FProtoSavedAccessState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Access")
	bool bUnlocked = false;
};

UCLASS(ClassGroup=(Proto), meta=(BlueprintSpawnableComponent))
class PROTO_API UProtoAccessComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UProtoAccessComponent();
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category="Proto|Access")
	void SetAccessData(UProtoAccessData* NewAccessData, bool bResetRuntimeState = true);

	UFUNCTION(BlueprintPure, Category="Proto|Access")
	UProtoAccessData* GetAccessData() const { return AccessData; }

	UFUNCTION(BlueprintPure, Category="Proto|Access")
	bool IsLocked() const;

	UFUNCTION(BlueprintPure, Category="Proto|Access")
	bool IsOwned() const;

	UFUNCTION(BlueprintPure, Category="Proto|Access")
	FGameplayTag GetOwnerTribe() const;

	UFUNCTION(BlueprintPure, Category="Proto|Access")
	FText GetPromptDetailText() const;

	UFUNCTION(BlueprintPure, Category="Proto|Access")
	FText GetAccessDisplayName() const;

	UFUNCTION(BlueprintPure, Category="Proto|Access")
	FText GetIllegalActionText() const;

	UFUNCTION(BlueprintPure, Category="Proto|Access")
	bool ShouldShowIllegalPrompt() const;

	UFUNCTION(BlueprintPure, Category="Proto|Access|Lock")
	bool CanBeLockpicked() const;

	UFUNCTION(BlueprintPure, Category="Proto|Access|Lock")
	int32 GetLockDifficultyValue() const;

	UFUNCTION(BlueprintPure, Category="Proto|Access|Lock")
	FText GetLockDifficultyText() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Access|Lock")
	bool CanAttemptLock(AActor* AccessingActor, FText& OutFailureMessage) const;

	UFUNCTION(BlueprintCallable, Category="Proto|Access|Lock")
	bool Unlock(AActor* AccessingActor, bool bRecordUnlockEvent = true);

	UFUNCTION(BlueprintCallable, Category="Proto|Access")
	FProtoAccessResult TryAccess(AActor* AccessingActor);

	UFUNCTION(BlueprintCallable, Category="Proto|Access|Crime")
	void ReportTheft(AActor* StealingActor, AActor* TheftTargetActor = nullptr) const;

	UFUNCTION(BlueprintCallable, Category="Proto|Access|Save")
	FProtoSavedAccessState MakeSaveData() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Access|Save")
	void ApplySaveData(const FProtoSavedAccessState& SaveData);

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Access|Data", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoAccessData> DefaultAccessData = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<UProtoAccessData> AccessData = nullptr;

	UPROPERTY(Transient)
	bool bUnlocked = false;

	bool HasKey(AActor* AccessingActor, const UProtoItemData* KeyItem) const;
	int32 GetHumanValue(AActor* AccessingActor, EProtoHumanAttribute HumanAttribute) const;
	int32 GetTalentValue(AActor* AccessingActor, const UProtoTalentData* TalentData) const;
	bool PassesAccessRoutes(AActor* AccessingActor, FText& OutFailureMessage) const;
	bool PassesCheckRoute(AActor* AccessingActor, const FProtoCheckRoute& CheckRoute) const;
	bool PassesHumanCheck(AActor* AccessingActor, FText& OutFailureMessage) const;
	bool PassesTalentCheck(AActor* AccessingActor, FText& OutFailureMessage) const;
	void RecordAccessEvent(AActor* AccessingActor, UProtoAccessData* SourceAccessData, bool bIllegalEvent) const;
};
