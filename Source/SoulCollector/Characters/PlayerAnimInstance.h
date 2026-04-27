#pragma once

#include "CoreMinimal.h"
#include "ActionState.h"
#include "Animation/AnimInstance.h"
#include "CharacterState.h"
#include "../Enemy/DeathPose.h"
#include "PlayerAnimInstance.generated.h"

UCLASS()
class SOULCOLLECTOR_API UPlayerAnimInstance : public UAnimInstance {
	GENERATED_BODY()

public:
	void NativeInitializeAnimation() override;

	void NativeUpdateAnimation(float DeltaSeconds) override;

private:
	// Returns true if the initialization was successful
	bool TryToInit();

	UPROPERTY(BlueprintReadOnly,
			  meta = (AllowPrivateAccess = "true"))
		class APlayerCharacter* PlayerCharacter{ nullptr };

	class UCharacterMovementComponent* CharacterMovement{ nullptr };

#pragma region Parameters

	UPROPERTY(BlueprintReadOnly,			  
			  Category = Movement,
			  meta = (AllowPrivateAccess = "true"))
		float GroundSpeed{ 0.0f };

	UPROPERTY(BlueprintReadOnly,
			  Category = Jump,
			  meta = (AllowPrivateAccess = "true"))
		bool IsFalling{ false };

	UPROPERTY(BlueprintReadOnly,
			  Category = State,
			  meta = (AllowPrivateAccess = "true"))
		ECharacterState CharacterState{ ECharacterState::ECS_Unequipped };

	UPROPERTY(BlueprintReadOnly,
			  Category = State,
			  meta = (AllowPrivateAccess = "true"))
		EActionState ActionState { EActionState::EAS_Unoccupied };

	UPROPERTY(BlueprintReadOnly,
			  Category = State,
			  meta = (AllowPrivateAccess = "true"))
		EDeathPose DeathPose { EDeathPose::EDP_Death1 };

#pragma endregion Parameters
};
