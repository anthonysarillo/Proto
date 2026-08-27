// Sarillo Creative Co.

#include "Subsystems/ProtoTimeSubsystem.h"

#include "Stats/Stats.h"

void UProtoTimeSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	SetTime(StartingGameDay, StartingGameHour);
}

void UProtoTimeSubsystem::Tick(float DeltaTime)
{
	if (!bAdvanceWithRealTime || GameMinutesPerRealSecond <= 0.f || DeltaTime <= 0.f)
	{
		return;
	}

	AdvanceTimeHours((GameMinutesPerRealSecond * DeltaTime) / 60.f);
}

TStatId UProtoTimeSubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(UProtoTimeSubsystem, STATGROUP_Tickables);
}

bool UProtoTimeSubsystem::IsTickable() const
{
	return !IsTemplate();
}

void UProtoTimeSubsystem::AdvanceTimeHours(float Hours)
{
	const float ClampedHours = FMath::Max(0.f, Hours);
	if (ClampedHours <= 0.f)
	{
		return;
	}

	TotalGameHours += ClampedHours;
	RecalculateDayHour();
	BroadcastTimeChangedIfNeeded();
}

void UProtoTimeSubsystem::SetTime(int32 NewGameDay, float NewGameHour)
{
	const int32 ClampedDay = FMath::Max(1, NewGameDay);
	const float ClampedHour = FMath::Clamp(NewGameHour, 0.f, 23.999f);
	TotalGameHours = static_cast<float>((ClampedDay - 1) * 24) + ClampedHour;
	RecalculateDayHour();
	BroadcastTimeChangedIfNeeded(true);
}

FText UProtoTimeSubsystem::GetFormattedTimeText() const
{
	const int32 WholeHour = FMath::FloorToInt(GameHour);
	const int32 Minute = FMath::Clamp(FMath::RoundToInt((GameHour - WholeHour) * 60.f), 0, 59);
	return FText::FromString(FString::Printf(TEXT("Day %d %02d:%02d"), GameDay, WholeHour, Minute));
}

FProtoSavedTimeState UProtoTimeSubsystem::MakeSaveData() const
{
	FProtoSavedTimeState SaveData;
	SaveData.GameDay = GameDay;
	SaveData.GameHour = GameHour;
	SaveData.TotalGameHours = TotalGameHours;
	return SaveData;
}

void UProtoTimeSubsystem::ApplySaveData(const FProtoSavedTimeState& SaveData)
{
	if (SaveData.TotalGameHours > 0.f)
	{
		TotalGameHours = SaveData.TotalGameHours;
		RecalculateDayHour();
		BroadcastTimeChangedIfNeeded(true);
		return;
	}

	SetTime(SaveData.GameDay, SaveData.GameHour);
}

void UProtoTimeSubsystem::RecalculateDayHour()
{
	TotalGameHours = FMath::Max(0.f, TotalGameHours);
	GameDay = FMath::FloorToInt(TotalGameHours / 24.f) + 1;
	GameHour = FMath::Fmod(TotalGameHours, 24.f);
	if (GameHour < 0.f)
	{
		GameHour += 24.f;
	}
}

void UProtoTimeSubsystem::BroadcastTimeChangedIfNeeded(bool bForce)
{
	const float ThresholdHours = BroadcastThresholdMinutes <= 0.f ? 0.f : BroadcastThresholdMinutes / 60.f;
	if (!bForce && LastBroadcastTotalGameHours >= 0.f && FMath::Abs(TotalGameHours - LastBroadcastTotalGameHours) < ThresholdHours)
	{
		return;
	}

	LastBroadcastTotalGameHours = TotalGameHours;
	OnTimeChanged.Broadcast(GameDay, GameHour);
}
