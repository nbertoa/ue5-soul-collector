#include "PlayerAnimInstance.h"

#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "PlayerCharacter.h"

void UPlayerAnimInstance::NativeInitializeAnimation() {
    Super::NativeInitializeAnimation();

    TryToInit();
}

void UPlayerAnimInstance::NativeUpdateAnimation(float DeltaSeconds) {
    Super::NativeUpdateAnimation(DeltaSeconds);

    if (TryToInit() == false) {
        return;
    }

    // Update ground speed
    check(CharacterMovement);
    const FVector CharacterVelocity = CharacterMovement->Velocity;
    GroundSpeed = UKismetMathLibrary::VSizeXY(CharacterVelocity);

    // Update is falling
    IsFalling = CharacterMovement->IsFalling();
    
    // Update character state
    check(PlayerCharacter);
    CharacterState = PlayerCharacter->GetCharacterState();

    // Update action state
    ActionState = PlayerCharacter->GetActionState();

    // Update death pose
    DeathPose = PlayerCharacter->GetDeathPose();
}

bool UPlayerAnimInstance::TryToInit() {
    if (PlayerCharacter == nullptr) {
        PlayerCharacter = Cast<APlayerCharacter>(TryGetPawnOwner());
        if (PlayerCharacter) {
            CharacterMovement = PlayerCharacter->GetCharacterMovement();
            check(CharacterMovement);
        }
    }

    return PlayerCharacter != nullptr;
}