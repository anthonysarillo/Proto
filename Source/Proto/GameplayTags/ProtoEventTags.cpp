// Sarillo Creative Co.


#include "ProtoEventTags.h"

namespace ProtoEventTags
{
	UE_DEFINE_GAMEPLAY_TAG(Event_Contact_NonPlayer, "Event.Contact.NonPlayer");
	UE_DEFINE_GAMEPLAY_TAG(Event_Pickup_Item, "Event.Pickup.Item");
	
	// Combat
	UE_DEFINE_GAMEPLAY_TAG(Event_Combat_DamagedByPlayer, "Event.Combat.DamagedByPlayer");
	UE_DEFINE_GAMEPLAY_TAG(Event_Combat_KilledByPlayer, "Event.Combat.KilledByPlayer");
	
	// Crime
	UE_DEFINE_GAMEPLAY_TAG(Event_Crime_StealFromOwnedTestContainer, "Event.Crime.StealFromOwnedTestContainer");
	UE_DEFINE_GAMEPLAY_TAG(Event_Crime_Theft_Witnessed, "Event.Crime.Theft.Witnessed");
	UE_DEFINE_GAMEPLAY_TAG(Event_Crime_Theft_Unwitnessed, "Event.Crime.Theft.Unwitnessed");
	UE_DEFINE_GAMEPLAY_TAG(Event_Crime_IllegalAccess_Witnessed, "Event.Crime.IllegalAccess.Witnessed");
	UE_DEFINE_GAMEPLAY_TAG(Event_Crime_IllegalAccess_Unwitnessed, "Event.Crime.IllegalAccess.Unwitnessed");
	UE_DEFINE_GAMEPLAY_TAG(Event_Crime_Assault_Witnessed, "Event.Crime.Assault.Witnessed");
	UE_DEFINE_GAMEPLAY_TAG(Event_Crime_Assault_Unwitnessed, "Event.Crime.Assault.Unwitnessed");
	UE_DEFINE_GAMEPLAY_TAG(Event_Crime_Murder_Witnessed, "Event.Crime.Murder.Witnessed");
	UE_DEFINE_GAMEPLAY_TAG(Event_Crime_Murder_Unwitnessed, "Event.Crime.Murder.Unwitnessed");
}
