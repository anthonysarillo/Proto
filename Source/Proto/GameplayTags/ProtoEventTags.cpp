// Sarillo Creative Co.


#include "ProtoEventTags.h"

namespace ProtoEventTags
{
	UE_DEFINE_GAMEPLAY_TAG(Event_Contact_NonPlayer, "Event.Contact.NonPlayer");
	UE_DEFINE_GAMEPLAY_TAG(Event_Pickup_Item, "Event.Pickup.Item")
	
	// Combat
	UE_DEFINE_GAMEPLAY_TAG(Event_Combat_DamagedByPlayer, "Event.Combat.DamagedByPlayer");
	UE_DEFINE_GAMEPLAY_TAG(Event_Combat_KilledByPlayer, "Event.Combat.KilledByPlayer");
	
	// Crime
	UE_DEFINE_GAMEPLAY_TAG(Event_Crime_StealFromOwnedTestContainer, "Event.Crime.StealFromOwnedTestContainer");
}
