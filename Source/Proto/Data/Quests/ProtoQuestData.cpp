// Sarillo Creative Co.


#include "Data/Quests/ProtoQuestData.h"

FProtoQuestStage UProtoQuestData::GetFirstStage() const
{
	return Stages.IsEmpty() ? FProtoQuestStage() : Stages[0];
}

bool UProtoQuestData::HasValidFirstStage() const
{
	return !Stages.IsEmpty() && Stages[0].StageNumber > 0;
}

const FProtoQuestStage* UProtoQuestData::FindStageByNumber(int32 StageNumber) const
{
	for (const FProtoQuestStage& Stage : Stages)
	{
		if (Stage.StageNumber == StageNumber)
		{
			return &Stage;
		}
	}

	return nullptr;
}

const FProtoQuestStage* UProtoQuestData::FindNextStageAfter(int32 StageNumber) const
{
	for (int32 StageIndex = 0; StageIndex < Stages.Num(); ++StageIndex)
	{
		if (Stages[StageIndex].StageNumber == StageNumber)
		{
			const int32 NextStageIndex = StageIndex + 1;
			return Stages.IsValidIndex(NextStageIndex) ? &Stages[NextStageIndex] : nullptr;
		}
	}

	return nullptr;
}

int32 UProtoQuestData::GetFirstStageNumber() const
{
	return HasValidFirstStage() ? Stages[0].StageNumber : INDEX_NONE;
}
