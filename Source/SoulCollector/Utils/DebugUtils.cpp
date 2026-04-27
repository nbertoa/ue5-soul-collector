#include "DebugUtils.h"

#include "DrawDebugHelpers.h"

// Define the custom log category declared in the header.
DEFINE_LOG_CATEGORY(LogDebugUtils);

void DebugUtils::Print(const FString& Msg,
                       const FColor& Color,
                       const int32 Key)
{
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(Key, 6.0f, Color, Msg);
	}

	// Use the project-specific log category instead of LogTemp.
	UE_LOG(LogDebugUtils, Warning, TEXT("%s"), *Msg);
}

void DebugUtils::DrawSphere(UWorld* World,
                            const FVector& Location,
                            const float Radius,
                            const bool Persistent)
{
	check(World);

	DrawDebugSphere(World, Location, Radius, 12,
	                FColor::MakeRandomColor(), Persistent, 5.0f);
}

void DebugUtils::DrawLine(UWorld* World,
                          const FVector& StartLocation,
                          const FVector& EndLocation)
{
	check(World);

	DrawDebugLine(World, StartLocation, EndLocation,
	              FColor::Red, true, -1.0f, 0.0f, 1.0f);
}

void DebugUtils::DrawPoint(UWorld* World,
                           const FVector& Location)
{
	check(World);

	DrawDebugPoint(World, Location, 15.0f, FColor::Red, true);
}

void DebugUtils::DrawVector(UWorld* World,
                            const FVector& Location,
                            const FVector& Direction)
{
	check(World);

	DebugUtils::DrawPoint(World, Location);
	DebugUtils::DrawLine(World, Location, Direction);
}
