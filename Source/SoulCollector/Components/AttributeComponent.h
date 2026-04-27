#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AttributeComponent.generated.h"


UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class SOULCOLLECTOR_API UAttributeComponent : public UActorComponent {
	GENERATED_BODY()

public:
	UAttributeComponent();

	void TickComponent(float DeltaTime, 
					   ELevelTick TickType, 
					   FActorComponentTickFunction* ThisTickFunction) override;

	float GetHealthPercent() const;

	float GetStaminaPercent() const;

	FORCEINLINE float GetStamina() const { return CurrentStamina; }

	FORCEINLINE int32 GetGoldCount() const { return GoldCount; }

	FORCEINLINE int32 GetSoulCount() const { return SoulCount; }

	void ReceiveDamage(const float Damage);

	void RecoverHealth(const float Amount);

	void RecoverStamina(const float Amount);

	void DecrementStamina(const float Amount);

	void ReceiveGold(const int32 Count);

	void ReceiveSoul();

	bool IsAlive() const;

protected:
	void BeginPlay() override;

private:
#pragma region Health

	UPROPERTY(EditAnywhere,
			  Category = "Attributes")
		float CurrentHealth{ 0.0f };

	UPROPERTY(EditAnywhere,
			  Category = "Attributes")
		float MaxHealth{ 100.0f };

#pragma endregion Health

#pragma region Stamina

	UPROPERTY(EditAnywhere,
			  Category = "Attributes")
		float CurrentStamina{ 0.0f };

	UPROPERTY(EditAnywhere,
			  Category = "Attributes")
		float MaxStamina{ 100.0f };

#pragma endregion Stamina

	int32 GoldCount{ 0 };

	int32 SoulCount{ 0 };
};
