#pragma once

#include "CoreMinimal.h"

UENUM(BlueprintType)
enum class EEnemyState : uint8 {	
	EES_Patrolling UMETA(DisplayName = "Patrolling"),
	EES_Dead UMETA(DisplayName = "Dead"),
	EES_Chasing UMETA(DisplayName = "Chasing"),
	EES_Attacking UMETA(DisplayName = "Attacking"),
	EES_Engaging UMETA(DisplayName = "Engaging"),
	EES_EngagingEnded UMETA(DisplayName = "Engaging Ended"),
};