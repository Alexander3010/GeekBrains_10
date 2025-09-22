// Fill out your copyright notice in the Description page of Project Settings.
#include "MyGameModeBase.h"
#include "MyCube.h"
#include "MessageEndpointBuilder.h"


void AMyGameModeBase::BusMessageHandler(const FBusStructMessage_NameGenerator& Message,
                                                const TSharedRef<IMessageContext, ESPMode::ThreadSafe>& Context)
{
	EventMessage(Message.bIsSecondName, Message.TextName);
}

void AMyGameModeBase::BusMessageHandlerNPCInfo(const FInfoNPC& Message,
	const TSharedRef<IMessageContext, ESPMode::ThreadSafe>& Context)
{
	EventMessageNPC(Message);
}

void AMyGameModeBase::BeginPlay()
{
	Super::BeginPlay();

	ReceiveEndPoint_NameGenerator = FMessageEndpoint::Builder("Resiever_AMyGameModeBase")
										.Handling<FBusStructMessage_NameGenerator>(this, &AMyGameModeBase::BusMessageHandler);

	if(ReceiveEndPoint_NameGenerator.IsValid())
		ReceiveEndPoint_NameGenerator->Subscribe<FBusStructMessage_NameGenerator>();
	
	ReceiveEndpoint_NPCInfo = FMessageEndpoint::Builder("Resiever_NPC_AMyGameModeBase")
									.Handling<FInfoNPC>(this, &AMyGameModeBase::BusMessageHandlerNPCInfo);

	if(ReceiveEndpoint_NPCInfo.IsValid())
		ReceiveEndpoint_NPCInfo->Subscribe<FInfoNPC>();
}
void AMyGameModeBase::EndPlay(EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	if(ReceiveEndPoint_NameGenerator.IsValid())
		ReceiveEndPoint_NameGenerator.Reset();
	if (ReceiveEndpoint_NPCInfo.IsValid())
		ReceiveEndpoint_NPCInfo.Reset();
}

TArray<FInfoNPC> AMyGameModeBase::GetNPCInfo()
{
	TArray<FInfoNPC> Result;
	return Result;
}

TArray<FString> AMyGameModeBase::GetSecondNames()
{
	TArray<FString> Result;
	FString OneRead;
	while (SecondNames.Dequeue(OneRead))
	{
		Result.Add(OneRead);
	}
	CurrentSecondName.Append(Result);
	return CurrentSecondName;
}

TArray<FString> AMyGameModeBase::GetFirstNames()
{
	{
		FScopeLock myScopeLock(&FirstNameMutex);
	
		return  FirstNames;		
	}		
}

TArray<int> AMyGameModeBase::GetAges()
{	
	return  Ages;		
}

void AMyGameModeBase::Clear()
{
	FirstNames.Empty();
	SecondNames.Empty();
	Ages.Empty();
	CurrentSecondName.Empty();
}

void AMyGameModeBase::EventMessage(bool bIsSecond, FString StringData)
{
	OnUpdateByNameGeneratorThreads.Broadcast(bIsSecond, StringData);
}

void AMyGameModeBase::EventMessageNPC(FInfoNPC InfoNPC)
{
	OnUpdateByThreadNPC.Broadcast(InfoNPC);

	UWorld *myWorld = GetWorld();
	if (myWorld)
	{
		FVector SpawnLoc = FVector(SpawnCuteCubeLoc.X + (cubeCout * SpawnCuteCubeLoc_Step.X), SpawnCuteCubeLoc.Y + (cubeCout * SpawnCuteCubeLoc_Step.Y), SpawnCuteCubeLoc.Z + (cubeCout * SpawnCuteCubeLoc_Step.Z));
		FRotator SpawnRot;
		AMyCube* myCuteCube;
		myCuteCube = Cast<AMyCube>(myWorld->SpawnActor(SpawnObjectThread, &SpawnLoc, &SpawnRot, FActorSpawnParameters()));
		if (myCuteCube)
		{
			myCuteCube->Init(InfoNPC);
			cubeCout++;
		}		
	}
}

void AMyGameModeBase::CreateSimpleMutexThread()
{
	for (int i = 0; i < 4; ++i)
	{
		bool bFlag = false;
		if (i%2)
			bFlag = true;
		class FMyMutex *MyRunnableClass_SimpleMutex = new FMyMutex(ColorThread, this, bFlag);
		CurrentRunningGameModeThread_SimpleMutex.Add(FRunnableThread::Create(MyRunnableClass_SimpleMutex, TEXT("SimpleMutex Thread"), 0, EThreadPriority::TPri_Normal));	
	}	 	
}
void AMyGameModeBase::CreateCollectableThread()
{
	class FMyCollectable *MyCollectable = new FMyCollectable(ColorThread, this);
	CurrentRunningGameModeThread_SimpleCollectable = FRunnableThread::Create(MyCollectable, TEXT("SimpleMutex Thread"), 0, EThreadPriority::TPri_Normal);
}
void AMyGameModeBase::StopSimpleMutexThreads()
{
	if (CurrentRunningGameModeThread_SimpleMutex.Num() > 0)
	{
		for (auto RunnableThread : CurrentRunningGameModeThread_SimpleMutex)
		{
			if (RunnableThread)
			{
				RunnableThread->Kill(true);	
			}						
		}
		CurrentRunningGameModeThread_SimpleMutex.Empty();
	}
	if (CurrentRunningGameModeThread_SimpleCollectable)
	{
		CurrentRunningGameModeThread_SimpleCollectable->Kill(true);
		CurrentRunningGameModeThread_SimpleCollectable = nullptr;
	}
}
