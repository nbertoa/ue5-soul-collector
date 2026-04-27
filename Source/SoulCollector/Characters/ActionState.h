#pragma once

#include "CoreMinimal.h"

UENUM(BlueprintType)
enum class EActionState : uint8 {
	EAS_Unoccupied UMETA(DisplayName = "Unoccupied"),
	EAS_HitReaction UMETA(DisplayName = "HitReaction"),
	EAS_Equipping UMETA(DisplayName = "Equipping"),
	EAS_Attacking UMETA(DisplayName = "Attacking"),
	EAS_Dodging UMETA(DisplayName = "Dodging"),
	EAS_Dead UMETA(DisplayName = "Dead")
};
