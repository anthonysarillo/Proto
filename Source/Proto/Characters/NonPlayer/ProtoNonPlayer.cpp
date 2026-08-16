// Sarillo Creative Co.


#include "ProtoNonPlayer.h"

#include "Contact/ProtoContactableComponent.h"
#include "GameFramework/CharacterMovementComponent.h"


AProtoNonPlayer::AProtoNonPlayer()
{
	PrimaryActorTick.bCanEverTick = false;
	
	GetCharacterMovement()->GetNavMovementProperties()->bUseAccelerationForPaths = true;
	
	GetMesh()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	ContactableComponent = CreateDefaultSubobject<UProtoContactableComponent>("ContactableComponent");
}



