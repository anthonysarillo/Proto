// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "ProtoAccessComponent.generated.h"

class UProtoAccessData;
class UProtoItemData;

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
	FText GetIllegalActionText() const;

	UFUNCTION(BlueprintPure, Category="Proto|Access")
	bool ShouldShowIllegalPrompt() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Access")
	FProtoAccessResult TryAccess(AActor* AccessingActor);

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
	bool PassesHumanCheck(AActor* AccessingActor, FText& OutFailureMessage) const;
	bool PassesTalentCheck(AActor* AccessingActor, FText& OutFailureMessage) const;
	void RecordAccessEvent(AActor* AccessingActor, UProtoAccessData* SourceAccessData, bool bIllegalEvent) const;
};
