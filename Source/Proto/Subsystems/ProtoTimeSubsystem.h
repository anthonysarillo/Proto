// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "Save/ProtoSaveTypes.h"
#include "ProtoTimeSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnProtoTimeChanged, int32, GameDay, float, GameHour);

UCLASS()
class PROTO_API UProtoTimeSubsystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Tick(float DeltaTime) override;
	virtual TStatId GetStatId() const override;
	virtual bool IsTickable() const override;

	UPROPERTY(BlueprintAssignable, Category="Proto|Time")
	FOnProtoTimeChanged OnTimeChanged;

	UFUNCTION(BlueprintCallable, Category="Proto|Time")
	void AdvanceTimeHours(float Hours);

	UFUNCTION(BlueprintCallable, Category="Proto|Time")
	void SetTime(int32 NewGameDay, float NewGameHour);

	UFUNCTION(BlueprintPure, Category="Proto|Time")
	int32 GetGameDay() const { return GameDay; }

	UFUNCTION(BlueprintPure, Category="Proto|Time")
	float GetGameHour() const { return GameHour; }

	UFUNCTION(BlueprintPure, Category="Proto|Time")
	float GetTotalGameHours() const { return TotalGameHours; }

	UFUNCTION(BlueprintPure, Category="Proto|Time")
	float GetTotalGameSeconds() const { return TotalGameHours * 3600.f; }

	UFUNCTION(BlueprintPure, Category="Proto|Time")
	FText GetFormattedTimeText() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Time")
	FProtoSavedTimeState MakeSaveData() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Time")
	void ApplySaveData(const FProtoSavedTimeState& SaveData);

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Time", meta=(AllowPrivateAccess="true", ClampMin="1"))
	int32 StartingGameDay = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Time", meta=(AllowPrivateAccess="true", ClampMin="0", ClampMax="23.999"))
	float StartingGameHour = 8.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Time", meta=(AllowPrivateAccess="true"))
	bool bAdvanceWithRealTime = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Time", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float GameMinutesPerRealSecond = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Time", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float BroadcastThresholdMinutes = 1.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Time", meta=(AllowPrivateAccess="true"))
	int32 GameDay = 1;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Time", meta=(AllowPrivateAccess="true"))
	float GameHour = 8.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Time", meta=(AllowPrivateAccess="true"))
	float TotalGameHours = 8.f;

	float LastBroadcastTotalGameHours = -1.f;

	void RecalculateDayHour();
	void BroadcastTimeChangedIfNeeded(bool bForce = false);
};
