// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include  "MyCollectable.h"
//need to control runnable
#include "HAL/RunnableThread.h"
//need for messageBus
#include "IMessageBus.h"
#include "MessageEndpoint.h"
#include "MyMutex.h"
#include "MyGameModeBase.generated.h"

/**
 * 
 */

USTRUCT(BlueprintType)
struct FInfoNPC
{
	GENERATED_BODY()
 
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Id = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString Name = "none";
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString SecondName = "none";
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FColor ColorNPC = FColor::White;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int Age = 0;
};

USTRUCT()
struct FBusStructMessage_NameGenerator
{
	GENERATED_BODY()
 
	bool bIsSecondName = false;
	FString TextName = "None";
	FBusStructMessage_NameGenerator(bool InBool = false, FString InText = "None") : bIsSecondName(InBool), TextName(InText) {}
 	
};

struct my_struct
{
	int32 Id;
	char Name;
	//std::string SecondName; //we 'can't use because requires string must to be trivially copyable, copy constructible, move constructible, copy assignable, and move assignable.
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnUpdateByNameGeneratorThreads, bool, bIsSecond, FString, StringData);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnUpdateByThreadNPC, FInfoNPC, InfoNPC);

UCLASS()
class THREADGB_API AMyGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable)
	FOnUpdateByNameGeneratorThreads OnUpdateByNameGeneratorThreads;
	UPROPERTY(BlueprintAssignable)
	FOnUpdateByThreadNPC OnUpdateByThreadNPC;
 	
	virtual void BeginPlay() override;
	virtual void EndPlay(EEndPlayReason::Type EndPlayReason) override;
 	
	//MessageBus Setting start
	// Message handler for FJumpNowMessage, called by the Message Bus when a message arrives
	void BusMessageHandler(const struct FBusStructMessage_NameGenerator& Message,
						const TSharedRef<IMessageContext, ESPMode::ThreadSafe>& Context);
	void BusMessageHandlerNPCInfo(const struct FInfoNPC& Message,
						const TSharedRef<IMessageContext, ESPMode::ThreadSafe>& Context);
	TSharedPtr<FMessageEndpoint, ESPMode::ThreadSafe> ReceiveEndPoint_NameGenerator;
	TSharedPtr<FMessageEndpoint, ESPMode::ThreadSafe> ReceiveEndpoint_NPCInfo;
	//MessageBus Setting endSpawnObjectThread
	
	TArray<FInfoNPC> GetNPCInfo();
	UFUNCTION(BlueprintCallable)
	TArray<FString> GetSecondNames();
	UFUNCTION(BlueprintCallable)
	TArray<FString> GetFirstNames();
	UFUNCTION(BlueprintCallable)
	TArray<int> GetAges();
	UFUNCTION(BlueprintCallable)
	void Clear();
	
	UFUNCTION(BlueprintCallable)
	void StopSimpleMutexThreads();
	UFUNCTION(BlueprintCallable)
	void CreateSimpleMutexThread();
	UFUNCTION(BlueprintCallable)
    void CreateCollectableThread();
	TArray<FRunnableThread*> CurrentRunningGameModeThread_SimpleMutex;
	FRunnableThread* CurrentRunningGameModeThread_SimpleCollectable;
	UPROPERTY(BlueprintReadWrite, Category = "SimpleCounter setting")
	FColor ColorThread;
	void EventMessage(bool bIsSecond, FString StringData);
	void EventMessageNPC(FInfoNPC InfoNPC);
	//SimpleMutex storage

	TArray<FString> FirstNames;
	TArray<int> Ages;
 	
	FCriticalSection FirstNameMutex;
	FCriticalSection SecondNameMutex;
	TQueue<FString,EQueueMode::Mpsc> SecondNames;
 
	FCriticalSection NPCInfoMutex;
	TArray<FInfoNPC> NPCInfo;
 

	TArray<FString> CurrentSecondName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SimpleMutex setting")
	TSubclassOf<class AMyCube> SpawnObjectThread;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SimpleMutex setting")
	FVector SpawnCuteCubeLoc;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SimpleMutex setting")
	FVector SpawnCuteCubeLoc_Step;
	int32 cubeCout =0;
	
};