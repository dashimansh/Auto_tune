#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Components/SphereComponent.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Components/PointLightComponent.h"
#include "AutoTuner.h"
#include "DronePawn.generated.h"

class ADroneHUD;
class AWindSystem;
class AMAVLinkBridge;

UCLASS()
class DOMINOS_API ADronePawn : public APawn
{
	GENERATED_BODY()

public:
	ADronePawn();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(
		class UInputComponent* PlayerInputComponent) override;

	UPROPERTY(VisibleAnywhere, Category = "Drone|Mesh")
	class USkeletalMeshComponent* BodyMesh;

	UPROPERTY(VisibleAnywhere, Category = "Drone|Mesh")
	class USceneComponent* FL_PropellerRoot;
	UPROPERTY(VisibleAnywhere, Category = "Drone|Mesh")
	class USceneComponent* FL_PropellerPivot;
	UPROPERTY(VisibleAnywhere, Category = "Drone|Mesh")
	class USkeletalMeshComponent* FL_PropellerMesh;

	UPROPERTY(VisibleAnywhere, Category = "Drone|Mesh")
	class USceneComponent* FR_PropellerRoot;
	UPROPERTY(VisibleAnywhere, Category = "Drone|Mesh")
	class USceneComponent* FR_PropellerPivot;
	UPROPERTY(VisibleAnywhere, Category = "Drone|Mesh")
	class USkeletalMeshComponent* FR_PropellerMesh;

	UPROPERTY(VisibleAnywhere, Category = "Drone|Mesh")
	class USceneComponent* BL_PropellerRoot;
	UPROPERTY(VisibleAnywhere, Category = "Drone|Mesh")
	class USceneComponent* BL_PropellerPivot;
	UPROPERTY(VisibleAnywhere, Category = "Drone|Mesh")
	class USkeletalMeshComponent* BL_PropellerMesh;

	UPROPERTY(VisibleAnywhere, Category = "Drone|Mesh")
	class USceneComponent* BR_PropellerRoot;
	UPROPERTY(VisibleAnywhere, Category = "Drone|Mesh")
	class USceneComponent* BR_PropellerPivot;
	UPROPERTY(VisibleAnywhere, Category = "Drone|Mesh")
	class USkeletalMeshComponent* BR_PropellerMesh;

	UPROPERTY(VisibleAnywhere, Category = "Drone|Physics")
	class UStaticMeshComponent* PhysicsBody;

	UPROPERTY(VisibleAnywhere, Category = "Drone|Collision")
	USphereComponent* CollisionSphere;

	UPROPERTY(VisibleAnywhere, Category = "Drone|Camera")
	class USpringArmComponent* SpringArm;

	UPROPERTY(VisibleAnywhere, Category = "Drone|Camera")
	class UCameraComponent* ThirdPersonCamera;

	UPROPERTY(VisibleAnywhere, Category = "Drone|Camera")
	class UCameraComponent* FPVCamera;

	UPROPERTY(VisibleAnywhere, Category = "Drone|Camera")
	class USceneComponent* GimbalRoot;

	UPROPERTY(VisibleAnywhere, Category = "Drone|Camera")
	class USceneComponent* GimbalYaw;

	UPROPERTY(VisibleAnywhere, Category = "Drone|Camera")
	class USceneComponent* GimbalPitch;

	UPROPERTY(VisibleAnywhere, Category = "Drone|Camera")
	class UCameraComponent* GimbalCamera;

	UPROPERTY(VisibleAnywhere, Category = "Drone|PiP")
	USceneCaptureComponent2D* PiPCapture;

	UPROPERTY(EditAnywhere, Category = "Drone|PiP")
	UTextureRenderTarget2D* PiPRenderTarget;

	UPROPERTY(VisibleAnywhere, Category = "Drone|GimbalView")
	USceneCaptureComponent2D* GimbalViewCapture;

	UPROPERTY(EditAnywhere, Category = "Drone|GimbalView")
	UTextureRenderTarget2D* GimbalViewRenderTarget;

	// Lights
	UPROPERTY(VisibleAnywhere, Category = "Drone|Lights")
	UPointLightComponent* Light_FL;
	UPROPERTY(VisibleAnywhere, Category = "Drone|Lights")
	UPointLightComponent* Light_FR;
	UPROPERTY(VisibleAnywhere, Category = "Drone|Lights")
	UPointLightComponent* Light_BL;
	UPROPERTY(VisibleAnywhere, Category = "Drone|Lights")
	UPointLightComponent* Light_BR;
	UPROPERTY(VisibleAnywhere, Category = "Drone|Lights")
	UPointLightComponent* Light_Front;
	UPROPERTY(VisibleAnywhere, Category = "Drone|Lights")
	UPointLightComponent* Light_Body;

	UPROPERTY(EditAnywhere, Category = "Drone|Lights")
	float LightBlinkSpeed = 1.5f;
	UPROPERTY(EditAnywhere, Category = "Drone|Lights")
	float LightIntensity = 8000.f;
	UPROPERTY(VisibleAnywhere, Category = "Drone|Lights")
	bool bArmLightsEnabled = true;
	UPROPERTY(VisibleAnywhere, Category = "Drone|Lights")
	bool bBodyLightsEnabled = true;

	// Gimbal
	UPROPERTY(EditAnywhere, Category = "Drone|Gimbal")
	float GimbalSmoothSpeed = 10.f;
	UPROPERTY(EditAnywhere, Category = "Drone|Gimbal")
	float GimbalPitchAngle = -30.f;
	UPROPERTY(EditAnywhere, Category = "Drone|Gimbal")
	float GimbalYawAngle = 0.f;
	UPROPERTY(EditAnywhere, Category = "Drone|Gimbal")
	float GimbalRotateSpeed = 60.f;
	UPROPERTY(VisibleAnywhere, Category = "Drone|Gimbal")
	bool bGimbalActive = false;
	UPROPERTY(EditAnywhere, Category = "Drone|Gimbal")
	float GimbalZoomSpeed = 5.f;
	UPROPERTY(EditAnywhere, Category = "Drone|Gimbal")
	float GimbalMinFOV = 10.f;
	UPROPERTY(EditAnywhere, Category = "Drone|Gimbal")
	float GimbalMaxFOV = 90.f;

	// PID — exposed so AutoTuner can update them
	UPROPERTY(EditAnywhere, Category = "Drone|PID")
	float Alt_Kp = 15.f;
	UPROPERTY(EditAnywhere, Category = "Drone|PID")
	float Alt_Ki = 0.05f;
	UPROPERTY(EditAnywhere, Category = "Drone|PID")
	float Alt_Kd = 5.f;

	UPROPERTY(EditAnywhere, Category = "Drone|PID")
	float Roll_Kp = 8.f;
	UPROPERTY(EditAnywhere, Category = "Drone|PID")
	float Roll_Ki = 0.05f;
	UPROPERTY(EditAnywhere, Category = "Drone|PID")
	float Roll_Kd = 3.f;

	UPROPERTY(EditAnywhere, Category = "Drone|PID")
	float Pitch_Kp = 8.f;
	UPROPERTY(EditAnywhere, Category = "Drone|PID")
	float Pitch_Ki = 0.05f;
	UPROPERTY(EditAnywhere, Category = "Drone|PID")
	float Pitch_Kd = 3.f;

	UPROPERTY(EditAnywhere, Category = "Drone|PID")
	float Yaw_Kp = 5.f;
	UPROPERTY(EditAnywhere, Category = "Drone|PID")
	float Yaw_Ki = 0.02f;
	UPROPERTY(EditAnywhere, Category = "Drone|PID")
	float Yaw_Kd = 2.f;

	// Wind System Reference — assign in editor
	UPROPERTY(EditAnywhere, Category = "Drone|Wind")
	AWindSystem* WindSystemRef;

	// MAVLink Bridge Reference — assign in editor
	UPROPERTY(EditAnywhere, Category = "Drone|MAVLink")
	AMAVLinkBridge* MAVLinkRef;

	// Auto Tuning
	UPROPERTY(EditAnywhere, Category = "Drone|AutoTune")
	bool bAutoTuning = false;

	UPROPERTY(VisibleAnywhere, Category = "Drone|AutoTune")
	FString TuneStatus = TEXT("IDLE");

	// Physics
	UPROPERTY(EditAnywhere, Category = "Drone|Physics")
	float Mass = 1.5f;
	UPROPERTY(EditAnywhere, Category = "Drone|Physics")
	float MaxRotorThrust = 2400.f;
	UPROPERTY(EditAnywhere, Category = "Drone|Physics")
	float MaxRotorSpeed = 3000.f;

	UPROPERTY(EditAnywhere, Category = "Drone|Feel")
	float ThrottleSpeed = 1800.f;
	UPROPERTY(EditAnywhere, Category = "Drone|Feel")
	float PitchSpeed = 1500.f;
	UPROPERTY(EditAnywhere, Category = "Drone|Feel")
	float RollSpeed = 1500.f;
	UPROPERTY(EditAnywhere, Category = "Drone|Feel")
	float YawSpeed = 200.f;
	UPROPERTY(EditAnywhere, Category = "Drone|Feel")
	float MaxTiltAngle = 60.f;

	UPROPERTY(EditAnywhere, Category = "Drone|Propellers")
	float PropellerSmoothSpeed = 5.f;

	// Trail
	UPROPERTY(EditAnywhere, Category = "Drone|Trail")
	float PathPointDistance = 50.f;
	UPROPERTY(EditAnywhere, Category = "Drone|Trail")
	int32 MaxPathPoints = 500;
	UPROPERTY(EditAnywhere, Category = "Drone|Trail")
	float TrailLineThickness = 3.f;
	UPROPERTY(EditAnywhere, Category = "Drone|Trail")
	bool bShowTrail = false;

	// Flight Modes
	UPROPERTY(VisibleAnywhere, Category = "Drone|Mode")
	bool bLoiterMode = false;
	UPROPERTY(VisibleAnywhere, Category = "Drone|Mode")
	bool bRTLMode = false;
	UPROPERTY(EditAnywhere, Category = "Drone|Mode")
	float RTLSpeed = 600.f;
	UPROPERTY(EditAnywhere, Category = "Drone|Mode")
	float RTLAcceptRadius = 150.f;

	// Waypoints
	UPROPERTY(VisibleAnywhere, Category = "Drone|Waypoint")
	bool bWaypointMode = false;
	UPROPERTY(VisibleAnywhere, Category = "Drone|Waypoint")
	int32 CurrentWaypointIndex = 0;
	UPROPERTY(EditAnywhere, Category = "Drone|Waypoint")
	float WaypointAcceptRadius = 150.f;
	UPROPERTY(EditAnywhere, Category = "Drone|Waypoint")
	float WaypointSpeed = 600.f;
	TArray<FVector> Waypoints;

	// Motors
	UPROPERTY(VisibleAnywhere, Category = "Drone|Motors")
	float Motor_FL = 0.f;
	UPROPERTY(VisibleAnywhere, Category = "Drone|Motors")
	float Motor_FR = 0.f;
	UPROPERTY(VisibleAnywhere, Category = "Drone|Motors")
	float Motor_BL = 0.f;
	UPROPERTY(VisibleAnywhere, Category = "Drone|Motors")
	float Motor_BR = 0.f;

	// Flight State
	UPROPERTY(VisibleAnywhere, Category = "Drone|Flight")
	float CurrentAltitude = 0.f;
	UPROPERTY(VisibleAnywhere, Category = "Drone|Input")
	float Input_Throttle = 0.f;
	UPROPERTY(VisibleAnywhere, Category = "Drone|Input")
	float Input_Pitch = 0.f;
	UPROPERTY(VisibleAnywhere, Category = "Drone|Input")
	float Input_Roll = 0.f;
	UPROPERTY(VisibleAnywhere, Category = "Drone|Input")
	float Input_Yaw = 0.f;
	UPROPERTY(VisibleAnywhere, Category = "Drone|Input")
	bool bJoystickMode = false;
	UPROPERTY(VisibleAnywhere, Category = "Drone|Input")
	bool bBraking = false;
	bool bFPVMode = false;

	// Military Data
	UPROPERTY(EditAnywhere, Category = "Drone|Military")
	FString DroneID = TEXT("DOMINOS-1");
	UPROPERTY(VisibleAnywhere, Category = "Drone|Military")
	float BatteryPercent = 100.f;
	UPROPERTY(EditAnywhere, Category = "Drone|Military")
	float BatteryDrainRate = 0.05f;
	UPROPERTY(VisibleAnywhere, Category = "Drone|Military")
	float DroneSpeed = 0.f;
	UPROPERTY(VisibleAnywhere, Category = "Drone|Military")
	float DroneHeading = 0.f;
	UPROPERTY(VisibleAnywhere, Category = "Drone|Military")
	FString FlightModeName = TEXT("MANUAL");
	UPROPERTY(VisibleAnywhere, Category = "Drone|Military")
	FString DroneStatus = TEXT("ACTIVE");
	UPROPERTY(VisibleAnywhere, Category = "Drone|Military")
	FString SignalStrength = TEXT("STRONG");
	UPROPERTY(VisibleAnywhere, Category = "Drone|Military")
	FString GPSStatus = TEXT("LOCKED");

	UPROPERTY()
	ADroneHUD* DroneHUD;

	// Collision
	UPROPERTY(EditAnywhere, Category = "Drone|Collision")
	float CrashSpeedThreshold = 500.f;
	UPROPERTY(VisibleAnywhere, Category = "Drone|Collision")
	bool bCrashed = false;
	UPROPERTY(EditAnywhere, Category = "Drone|Collision")
	float BounceForce = 0.3f;
	UPROPERTY(EditAnywhere, Category = "Drone|Collision")
	float SphereRadius = 80.f;

private:
	// Old single PID state (kept for RTL/landing)
	struct FPIDState
	{
		float Integral = 0.f;
		float PrevError = 0.f;
		void Reset() { Integral = 0.f; PrevError = 0.f; }
	};
	FPIDState PID_Alt;
	float ComputePID(FPIDState& State, float Kp, float Ki,
		float Kd, float Error, float DeltaTime);

	// Auto Tuners — one per axis
	FAutoTuner Tuner_Alt;
	FAutoTuner Tuner_Roll;
	FAutoTuner Tuner_Pitch;
	FAutoTuner Tuner_Yaw;

	// Wind disturbance tracking
	FVector LastWindForce = FVector::ZeroVector;
	float WindDisturbanceMagnitude = 0.f;

	// Auto tune send timer
	float TuneSendTimer = 0.f;

	void ApplyWindForce(float DeltaTime);
	void UpdateAutoTuner(float DeltaTime);
	void SendGainsToMAVLink();
	void OnStartAutoTune();
	void OnStopAutoTune();

	FVector DroneVelocity = FVector::ZeroVector;
	float CurrentPitch = 0.f;
	float CurrentRoll  = 0.f;
	float TargetAltitude = 0.f;
	float Target_Throttle = 0.f;
	float Target_Pitch = 0.f;
	float Target_Roll  = 0.f;
	float Target_Yaw   = 0.f;
	float SmoothMotor_FL = 0.f;
	float SmoothMotor_FR = 0.f;
	float SmoothMotor_BL = 0.f;
	float SmoothMotor_BR = 0.f;
	float CurrentGimbalPitch = -30.f;
	float CurrentGimbalYaw   = 0.f;
	float GimbalCurrentFOV   = 80.f;

	float LightBlinkTimer = 0.f;
	bool  bLightsOn = true;
	float BodyPulseTimer = 0.f;
	float FrontStrobeTimer = 0.f;

	TArray<FVector> FlightPath;
	FVector LastRecordedPos = FVector::ZeroVector;

	TArray<FVector> RTLPath;
	int32 CurrentRTLIndex    = 0;
	bool  bRTLFollowingPath  = false;
	bool  bRTLHovering       = false;

	FVector LoiterPosition = FVector::ZeroVector;
	FVector HomePosition   = FVector::ZeroVector;

	FTimerHandle BrakeTimerHandle;
	FTimerHandle CrashTimerHandle;

	float PropAngle_FL = 0.f;
	float PropAngle_FR = 0.f;
	float PropAngle_BL = 0.f;
	float PropAngle_BR = 0.f;

	// Mission
	bool  bMissionMode = false;
	int32 CurrentMissionIndex = 0;
	float MissionSpeed = 600.f;
	float MissionAcceptRadius = 200.f;

	// Landing
	bool  bLandingMode = false;
	float LandingSpeed = 200.f;
	float LandTargetZ  = 0.f;

	// Military internals
	float SignalTimer = 0.f;
	float AltHistory[60];
	float SpdHistory[60];
	int32 HistoryIndex = 0;
	float HistoryTimer = 0.f;

	void ApplyManualFlight(float DeltaTime);
	void ApplyLoiterFlight(float DeltaTime);
	void ApplyRTLFlight(float DeltaTime);
	void ApplyWaypointFlight(float DeltaTime);
	void ApplyMissionFlight(float DeltaTime);
	void ApplyLandingFlight(float DeltaTime);
	void UpdateMotorValues();
	void SpinPropellers(float DeltaTime);
	void UpdateGimbal(float DeltaTime);
	void UpdateLights(float DeltaTime);
	void UpdateHUD();
	void UpdateMilitaryData(float DeltaTime);
	void UpdateCameras();
	void RecordFlightPath();
	void DrawFlightTrail();
	void ClearFlightPath();
	void DrawWaypoints();
	void ResetBrake();
	void ResetCrash();
	void HandleCollision(const FHitResult& Hit, FVector ImpactNormal);
	bool GetGroundHeight(FVector Position, float& OutGroundZ);
	void CheckGroundCollision(FVector& NewPos);

	UFUNCTION()
	void OnDroneHit(
		UPrimitiveComponent* HitComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		FVector NormalImpulse,
		const FHitResult& Hit);

	void OnThrottleUp(float Value);
	void OnThrottleDown(float Value);
	void OnPitch(float Value);
	void OnRoll(float Value);
	void OnYawLeft();
	void OnYawLeftReleased();
	void OnYawRight();
	void OnYawRightReleased();
	void OnKeyThrottleUp(float Value);
	void OnKeyThrottleDown(float Value);
	void OnKeyPitch(float Value);
	void OnKeyRoll(float Value);
	void OnKeyYawLeft();
	void OnKeyYawLeftReleased();
	void OnKeyYawRight();
	void OnKeyYawRightReleased();
	void OnToggleCamera();
	void OnToggleInputMode();
	void OnToggleGimbal();
	void OnToggleHUD();
	void OnToggleMinimap();
	void OnToggleArmLights();
	void OnToggleBodyLights();
	void OnToggleTrail();
	void OnGimbalPitchUp(float Value);
	void OnGimbalPitchDown(float Value);
	void OnGimbalYawLeft(float Value);
	void OnGimbalYawRight(float Value);
	void OnGimbalZoomIn();
	void OnGimbalZoomOut();
	void OnBrake();
	void OnClearTrail();
	void OnLoiterToggle();
	void OnRTLToggle();
	void OnAddWaypoint();
	void OnStartWaypoint();
	void OnClearWaypoints();
	void OnToggleMissionPanel();
	void OnMissionNextField();
	void OnMissionAddWaypoint();
	void OnMissionClearAll();
	void OnStartMission();
	void OnToggleAutoTune();
};
