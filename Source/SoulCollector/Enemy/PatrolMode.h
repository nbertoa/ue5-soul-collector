#pragma once

#include "CoreMinimal.h"

UENUM(BlueprintType)
enum class EPatrolMode : uint8 {
	EPM_Loop UMETA(DisplayName = "Loop"),
	EPM_BackAndForth UMETA(DisplayName = "Back And Forth"),
};
