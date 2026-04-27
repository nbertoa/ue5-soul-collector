#pragma once

#include "CoreMinimal.h"

/** Custom log category for debug utilities. */
DECLARE_LOG_CATEGORY_EXTERN(LogDebugUtils, Log, All);

/**
 * Static utility class providing debug drawing and logging helpers.
 * Not instantiable — all methods are static.
 * Wrap calls in UE_BUILD_SHIPPING guards or remove before shipping.
 */
class SOULCOLLECTOR_API DebugUtils
{
public:
	DebugUtils() = delete;
	~DebugUtils() = delete;
	DebugUtils(const DebugUtils& Other) = delete;
	const DebugUtils& operator=(const DebugUtils& Other) = delete;

	/** Prints a message to the screen and to the output log. */
	static void Print(const FString& Msg,
	                  const FColor& Color = FColor::MakeRandomColor(),
	                  const int32 Key = -1);

	/** Draws a debug sphere at the given world location. */
	static void DrawSphere(UWorld* World,
	                       const FVector& Location,
	                       const float Radius = 8.0f,
	                       const bool Persistent = false);

	/** Draws a persistent debug line between two world locations. */
	static void DrawLine(UWorld* World,
	                     const FVector& StartLocation,
	                     const FVector& EndLocation);

	/** Draws a persistent debug point at the given world location. */
	static void DrawPoint(UWorld* World,
	                      const FVector& Location);

	/** Draws a debug point at Location and a line toward Direction. */
	static void DrawVector(UWorld* World,
	                       const FVector& Location,
	                       const FVector& Direction);
};
