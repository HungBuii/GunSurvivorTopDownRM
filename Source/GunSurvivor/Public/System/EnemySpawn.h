// Hungg ne

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EnemySpawn.generated.h"

class AEnemy;

UCLASS()
class GUNSURVIVOR_API AEnemySpawn : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AEnemySpawn();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	/** Spawn */
	void SpawnEnemy();
	
private:
	/** Spawn Distance */	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category= "Spawn Distance", meta = (AllowPrivateAccess = "true"))
	float SpawnDistance = 400.f;
	
	/** Enemy */	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category= "Enemy", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<AEnemy> EnemyClass;
	
	/** Time Spawn */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category= "Time Spawn", meta = (AllowPrivateAccess = "true"))
	float TimeSpawned = 1.f;
	
	FTimerHandle SpawnTimer;
};
