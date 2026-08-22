// Sarillo Creative Co.


#include "ProtoPlayerState.h"

#include "Characters/Player/Components/ProtoConditionComponent.h"
#include "Characters/Player/Components/ProtoHumanComponent.h"
#include "Characters/Player/Components/ProtoProgressionComponent.h"

AProtoPlayerState::AProtoPlayerState()
{
	ProgressionComponent = CreateDefaultSubobject<UProtoProgressionComponent>("ProgressionComponent");
	ConditionComponent = CreateDefaultSubobject<UProtoConditionComponent>("ConditionComponent");
	HumanComponent = CreateDefaultSubobject<UProtoHumanComponent>("HumanComponent");
}
