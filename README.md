# AI Directed Study Unreal Agility Arena
This collection of individual projects from the book `AI in Unreal Engine 5` was done by Brian Simmons in the Fall 2026 semester. This README explains how this repository is structured, useful information to run project, and brief overview of chapters.

## Repository Information
- Unreal Engine Version: `5.7.4`
- C++ project and not a blueprint project. 
- Tracks progression of each chapters starting from Ch. 8 to Ch. 14 (this is where the book focuses on C++, requiring C++ only project)
- Branches for chapters are labeled `chapter<#>-start` and `chapter<#>-end`, where the hashtag correlates to the chapter number.
- C++ development in Unreal is resource intensive, especially on memory. My specs were `CPU: Intel i9`, `Mem: 32GB`, `GPU: Nvidia 2070 Super`, `Storage: 2TB`. Often my memory was approximately 80% to 90% utilized. I used jetbrains Rider IDE for all of my development after testing VSCode and Visual Studio. Rider IDE is free for non-commercial use and I recommend using it as it has extremely good Unreal Engine support, jetbrains also provides free IDE's for students.

## Levels
Brief explanation of each level: what's happening in it and the important files / assets that drive the functionality.

### Gym_NavMesh_01
Entity moves to glowing arrow weaving through the obstacles

- Use of NavMeshBoundsVolume to create navmesh pathfinding graph.
- Blueprint only character BP_NavMeshAgent includes movement logic.

### Gym_NavMesh_02
Entity moves to glowing arrow dealing with different cost of landscape and blocked path.

- Uses NavModifierVolume to separate wooden bridge and the 'mud' it sits on top.
- Modifies RecastNavMesh to show advanced navigation mesh graph data.

### Gym_NavMesh_03 [Not working correctly at this moment]
Entity moves to glowing arrow which seats on separate navigation mesh by using a navigation link to connection separate navigation meshes.

- Use of NavLinkProxy that allows connection of separate navigation meshes.

### Gym_NavMesh_04
Entity moves through continuous changing environment to try and reach glowing arrow.

- NavMesh is computed during runtime as environment changes (i.e., floating middle platform raises and lowers)
- RecastNavMesh-Default is changed to dynamic by modifying Runtime -> Runtime Generation = Dynamic

### Gym_NavMesh_05
Two entities move to the glowing arrow taking different paths.

- Each entity uses a Filter Class to internally modify the navigation graph weights which impact the final path taken.

### Gym_NavMesh_06
Several entities move between large environment crossing between each other until reaching their specific glowing arrows.

- Entities use built in Reciprocal Velocity Obstacles (RVO) which is advanced obstacle avoidance.

### Gym_NavMesh_07
Several entities move between large environment crossing between each other until reaching their specific glowing arrows, now with increased obstacles to funnel entities into tight spaces.

- Entities use built in Reciprocal Velocity Obstacles (RVO) which is advanced obstacle avoidance.

### Gym_BehaviorTree_01
Entity randomly chooses a waypoint to move to, this process repeats as destinations are reached.

Entity is programmed to have a battery level. While the battery level is near full, entity will run. While the battery level nears empty, entity will walk. Once empty, entity will stand still to recharge it's battery. Logic implemented `BT_Roamer_Dummy` behavior tree asset

- Files (Unreal Assets): `AIRoamerDummyController`, `BT_RoamerDummy`, `BB_Dummy`, `BP_RoamerDummyCharacter`
- Files (C++): `BaseDummyAIController.h/cpp`, `BaseDummyCharacterFixed.h/cpp` , `BTTask_FindRandomLocation.h/cpp`, `BTService_BatteryCheck.h/cpp`, `BTTask_PlayMontage.h/cpp`, `BatteryIndicatorComponent.h/cpp`

### Gym_BehaviorTree_02
Entity randomly chooses target to fire projectile at, process repeats as targets are shot.

- Files (Unreal Assets): `AIGunnerDummyController`, `BT_GunnerDummy`, `BB_GunnerDummy`, `BP_GunnerDummy`, `BP_Target`
- Files (C++): `BTTask_FindAvailableTarget.h/cpp`, `BTService_SetAmmo.h/cpp`, `BTDecorator_CheckTagOnActor.h/cpp`, `BaseTarget.h/cpp`, `BaseWeaponComponent.h/cpp`, `BaseGunBullet.h/cpp`, `AnimNotify_Shoot.h/cpp`

### Gym_PerceptionSystem_01
Entity shoots at target once security camera registers perceivable object in its vision. Targets sit upon successful hit.

- Files (Unreal Assets): `BP_SecurityCam`, `AISecurityCamController`
- Files (C++): `BaseSecurityCamAIController.h/cpp`, `BaseSecurityCam.h/cpp`, `BaseDummyAIController.h/cpp`

### Gym_PerceptionSystem_02
Shows the ability to 'scramble' the perception stimuli source so the security camera can't see.

The scrambler delays the registering of itself as a perception stimuli source with a random delay between 4 and 6 seconds.

- Files (Unreal Assets): `BP_Scrambler`

### Gym_EQS_01
Entity uses Environment Query System to find available targets to fire projectile at.

- Files (Unreal Assets): `AIEQSGunnerDummyController`, `BT_EQSGunnerDummy`, `EQS_FindTarget`

### Gym_StateTree_01
Entity perceives sound within a range and investigates the source. Continues this process as sounds are emitted.

- Files (Unreal Assets): `ST_NoiseEmitter`, `STAI_Guard`, `STT_EmitNoise`, `AIGuardController`
- Files (C++): `BaseGuardAIController.h/cpp`

### Gym_MassEntity_01
Uses MassEntity plugin to efficiently spawn multiple static dummy objects.

- Files (Unreal Assets): `ME_DebugVisualizationConfig`, `EQS_SpawnEntitiesOnGrid`

### Gym_MassEntity_02
Uses MassEntity to spawn entities with adaptive level-of-detail. Spawned entities range in their animation (or lack there-of) depending on whether they are in appropriate camera view and distance.

- Files (Unreal Assets): `ME_AudienceConfig`, `EQS_SpawnEntitiesOnGrid_ZOffset`

### Gym_SmartObject_01
Entity uses Environment Query System to move around level deciding when to fire projectiles. Randomly the firearm will malfunction, requiring the entity go to the workbench and repair it. The workbench is implemented using Unreal's SmartObject system.

- Files (Unreal Assets): `BT_Tinkerer`, `BB_Tinkerer`, `BP_Tinkerer`, `EQS_FindShootLocation`, `EQS_FindWorkbench`, `SOD_Workbench`, 
- Files (C++): `BTTask_TossCoin.h/cpp`

## Chapter Project Overview
Brief explanation of each chapter and the resulting project that ensued.

### Chapter 1 - 2

No project, AI concept introduction

### Chapter 3 - 6 NavMesh
**Entity has the ability to move through a level with geometry**

- Using NavMesh Bounds Volume for pathfinding graph creation
- Maps: `Gym_NavMesh_01`, `Gym_NavMesh_02`, `Gym_NavMesh_03`, `Gym_NavMesh_04`, `Gym_NavMesh_05`, `Gym_NavMesh_06`, `Gym_NavMesh_07`,

### Chapter 7
Introduction of Behavior Tree concept

### Chapter 8
**Entity can only move if has appropriate battery charge**

- Creating a unreal engine behavior tree
- Create correlating blackboard 
- Create custom behavior tree task (BT_TaskNode)
- Create two custom behavior tree service (BT_Service)
- Create ai controller using unreal parent class (AIController)
- Create basic character using unreal parent class (Character)
- Create battery indicator for basic character
- Maps: `Gym_BehaviorTree_01`

### Chapter 9
**Entity has the ability to shoot at targets**

- Create custom behavior tree decorator
- Create three new behavior tree task
- Create one new behavior tree service
- Maps: `Gym_BehaviorTree_02`

### Chapter 10
**Entity can utilize sight and hearing**

- Create security camera component that implements unreal perception system
- Assign perception stimuli source to entities that emit perception information
- Maps: `Gym_PerceptionSystem_01`, `Gym_PerceptionSystem_02` 

### Chapter 11
**Entity given ability to environment query system to find available targets**

- Create EQS asset
- Create AI Controller that uses the EQS asset for finding targets
- Maps: `Gym_EQS_01` 

### Chapter 12

- Maps: `Gym_StateTree_01` 

### Chapter 13
- Maps: `Gym_MassEntity_01`, `Gym_MassEntity_02` 

### Chapter 14
- Maps: `Gym_SmartObject_01` 