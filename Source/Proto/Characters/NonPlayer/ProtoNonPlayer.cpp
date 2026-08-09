// Sarillo Creative Co.


#include "ProtoNonPlayer.h"

#include "GameFramework/CharacterMovementComponent.h"


AProtoNonPlayer::AProtoNonPlayer()
{
	PrimaryActorTick.bCanEverTick = false;
	
	GetCharacterMovement()->GetNavMovementProperties()->bUseAccelerationForPaths = true;
}



