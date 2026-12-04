// Hungg ne

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Bullet.generated.h"

UCLASS()
class GUNSURVIVOR_API ABullet : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABullet();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;
	
	void Launch(FVector2D BulletDirection);
	
	void OnWaitTimerTimeoutToDestroy();
	
	UFUNCTION()
	void OverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int OtherBodyIndex, bool FromSweep, const FHitResult& SweepResult);
	
	void DisableBullet();
	
private:
	/** Bullet */
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	class USphereComponent* SphereComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	class UPaperSpriteComponent* BulletSprite;
	
	/** Direction Bullet when fired  */
	FVector2D Direction;
	
	/** Speed  */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category= "Speed", meta = (AllowPrivateAccess = "true"))
	float Speed = 100.f;
	
	/** Time to destroy Bullet  */
	FTimerHandle DestroyBulletTimerHandle;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category= "Timer", meta = (AllowPrivateAccess = "true"))
	float TimerCount = 2.f;
	
	/** Status bullet  */
	bool bIsDisable = false;
	
};
