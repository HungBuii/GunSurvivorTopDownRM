// Hungg ne

#pragma once

#include "CoreMinimal.h"
#include "InputActionValue.h"
#include "PaperZDCharacter.h"
#include "Hero.generated.h"

class UInputAction;
class UPaperSpriteComponent;
class UCameraComponent;
class USpringArmComponent;


UCLASS()
class GUNSURVIVOR_API AHero : public APaperZDCharacter
{
	GENERATED_BODY()
	
public:
	AHero();
	
protected:
	virtual void BeginPlay() override;
	
	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	
	/** Move action */
	void Move(const FInputActionValue& Value);
	void MoveCompleted();
	
	/** Fire action */
	void Fire();
	
public:
	/** Get Alive */
	bool IsStillAlive() const { return bIsAlive; }
	
protected:
	/** Update direction hero */
	void UpdateDirection(float MoveDirection);
	
	/** Rotate Gun */
	void RotateGunDirection();
	
public:
	/** Get/Set HP */
	float GetHP();
	
	void SetHP(float NewHP);
	
	/** Take damage */
	void TakeDamage();
	
	/** Die Action */
	void Died();
	
	virtual void Tick(float DeltaTime) override;
	
	/** Get move value when press button */
	UFUNCTION(BlueprintCallable, Category = "Input Value")
	FVector2D GetCurrentMoveValue() const;
	
private:
	/** HP */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category= "Hero Properties", meta = (AllowPrivateAccess = "true"))
	float HP = 100.f;
	
	/** Alive? */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category= "Hero Properties", meta = (AllowPrivateAccess = "true"))
	bool bIsAlive = true;
	
	/** Camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* SpringArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	UCameraComponent* Camera;
	
	/** Input */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category= "Input", meta = (AllowPrivateAccess = "true"))
	class UInputMappingContext* InputMappingContext;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category= "Input", meta = (AllowPrivateAccess = "true"))
	UInputAction* MoveAction;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category= "Input", meta = (AllowPrivateAccess = "true"))
	UInputAction* FireAction;
	
	/** Speed */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category= "Speed", meta = (AllowPrivateAccess = "true"))
	float Speed = 100.f;
	
	float CurrentSpeed = 0.f;
	
	/** Store move value when press button */
	FVector2D CurrentMoveValue = FVector2D::ZeroVector;
	
	/** Gun */
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	USceneComponent* GunParent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	UPaperSpriteComponent* GunSprite;
	
	/** Bullet */
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	USceneComponent* BulletSpawnPosition;
	
	UPROPERTY(EditDefaultsOnly, Category= "Bullet", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<class ABullet> BulletActorToSpawn;
	
	/** Movement limit value within the map */
	UPROPERTY(EditDefaultsOnly, Category= "Movement Limit", meta = (AllowPrivateAccess = "true"))
	float LimitValueMovement = 130.f;
};
