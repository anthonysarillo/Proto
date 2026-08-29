// Sarillo Creative Co.

#pragma once

#include "NativeGameplayTags.h"

namespace ProtoEventTags
{
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Contact_NonPlayer);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Pickup_Item);
	
	// Combat
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Combat_DamagedByPlayer);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Combat_KilledByPlayer);
	
	// Crime
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Crime_StealFromOwnedTestContainer);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Crime_Theft_Witnessed);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Crime_Theft_Unwitnessed);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Crime_IllegalAccess_Witnessed);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Crime_IllegalAccess_Unwitnessed);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Crime_Assault_Witnessed);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Crime_Assault_Unwitnessed);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Crime_Murder_Witnessed);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Crime_Murder_Unwitnessed);
}
