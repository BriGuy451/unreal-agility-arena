# AI Directed Study Unreal Agility Arena (AI in Unreal Engine 5)
This collection of individual projects from the book `AI in Unreal Engine 5` was done by Brian Simmons in the Fall 2026 semester. This README explains how this repository is structured, useful information to run project, and brief overview of chapters.

## Repository Information
- Unreal Engine Version: `5.7.4`
- C++ project and not a blueprint project.
- `main` branch includes completed project.
- Branches for chapters are labeled `chapter<#>-start` and `chapter<#>-end`, where the hashtag correlates to the chapter number. (subsequent chapters are cumulative)
- Does not include branches from Chapter 1 - 7 because the book does this chapter in a separate blueprint based project. I migrated those projects into this `C++` project since it can include blueprint made entities.
- C++ development in Unreal is resource intensive, especially on memory. My specs were `CPU: Intel i9`, `Mem: 32GB`, `GPU: NVIDIA 2070 Super`, `Storage: 2TB`. Often my memory was approximately 80% to 90% utilized. I used jetbrains Rider IDE for all of my development after testing VSCode and Visual Studio. Rider IDE is free for non-commercial use and I recommend using it as it has extremely good Unreal Engine support, jetbrains also provides free IDE's for students. VSCode is a viable approach as long as you don't want to use C++ intellisense, but this requires either finding an extension to use or already being extremely familiar with the Unreal engine API.

## Levels
Brief explanation of each level: what's happening in it and the important files / assets that drive functionality.

- If the label is `Files (Unreal Assets)`, the files are under the Content directory.
- If the label is `Files (C++)`, the files are under the Source directory which can only be seen in a code editor or by making sure C++ classes are shown in the Content Browser.

### Gym_NavMesh_01
Entity moves to glowing arrow weaving through the obstacles.

- **Outliner**: `BP_NavMeshAgent`, `NavMeshBoundsVolume`, `RecastNavMesh-Default`, `NS_Target`
- **Files (Unreal Assets)**: `BP_NavMeshAgent`

![](./Readme_Images/Gym_NavMesh_01.png)

### Gym_NavMesh_02
Entity moves to glowing arrow dealing with different cost of landscape and blocked path.

Uses NavModifierVolume to separate wooden bridge and the 'mud' it sits on top. Modifies RecastNavMesh to show advanced navigation mesh graph data.

- **Outliner**: `NavModifierVolume`, `NavModifierVolume2`, `NavModifierVolume3`, `BP_NavMeshAgent`, `NavMeshBoundsVolume`, `RecastNavMesh-Default`, `NS_Target`
- **Files (Unreal Assets)**: `BP_NavMeshAgent`

![](./Readme_Images/Gym_NavMesh_02.png)

### Gym_NavMesh_03 [Not working correctly at this moment]
Entity moves to glowing arrow which seats on separate navigation mesh by using a navigation link to connection separate navigation meshes.

Use of NavLinkProxy that allows connection of separate navigation meshes.

- **Outliner**: `NavLinkProxy`, `NavMeshBoundsVolume`, `NavMeshBoundsVolume2`, `RecastNavMesh-Default`, `BP_NavMeshAgent`, `NS_Target`
- **Files (Unreal Assets)**: `Nav_Area_Bridge`, `Nav_Area_Mud`, `BP_NavMeshAgent`

![](./Readme_Images/Gym_NavMesh_03.png)

### Gym_NavMesh_04
Entity moves through continuous changing environment to try and reach glowing arrow.

NavMesh is computed during runtime as environment changes (i.e., floating middle platform raises and lowers). RecastNavMesh-Default is changed to dynamic by modifying Runtime -> Runtime Generation = Dynamic

- **Outliner**: `BP_MovingPlatform` `BP_NavMeshAgent`, `NavMeshBoundsVolume`, `RecastNavMesh-Default`, `NS_Target`
- **Files (Unreal Assets)**: `BP_MovingPlatform`, `BP_NavMeshAgent`

![](./Readme_Images/Gym_NavMesh_04.png)

### Gym_NavMesh_05
Two entities move to the glowing arrow taking different paths.

Each entity uses a Filter Class to internally modify the navigation graph weights which impact the final path taken.

- **Outliner**: `BP_NavMeshAgent x2`, `NavModifierVolume`, `NavModifierVolume2`, `NavModifierVolume3`, `NavMeshBoundsVolume`, `RecastNavMesh-Default`, `NS_Target`
- **Files (Unreal Assets)**:  `NavFilter_MudWalker`, `BP_NavMeshAgent`

![](./Readme_Images/Gym_NavMesh_05.png)

### Gym_NavMesh_06
Several entities move between large environment crossing between each other until reaching their specific glowing arrows.

Entities use built in Reciprocal Velocity Obstacles (RVO) which is advanced obstacle avoidance.

- **Outliner**: `BP_NavMeshAgent x8`, `NavMeshBoundsVolume`, `RecastNavMesh-Default`, `NS_Target x8`
- **Files (Unreal Assets)**: `BP_NavMeshAgent`

![](./Readme_Images/Gym_NavMesh_06.png)

### Gym_NavMesh_07
Several entities move between large environment crossing between each other until reaching their specific glowing arrows, now with increased obstacles to funnel entities into tight spaces demonstrating effectiveness of obstacle avoidance.

Entities use built in Reciprocal Velocity Obstacles (RVO) which is advanced obstacle avoidance.

- **Outliner**: `BP_NavMeshAgent x8`, `NavMeshBoundsVolume`, `RecastNavMesh-Default`, `NS_Target x8`
- **Files (Unreal Assets)**: `BP_NavMeshAgent`

![](./Readme_Images/Gym_NavMesh_07.png)

### Gym_BehaviorTree_01
Entity randomly chooses a waypoint to move to, this process repeats as destinations are reached.

Entity is programmed to have a battery level. While the battery level is near full, entity will run. While the battery level nears empty, entity will walk. Once empty, entity will stand still to recharge it's battery. Logic implemented `BT_Roamer_Dummy` behavior tree asset

- **Outliner**: `BP_RoamerDummyCharacter`, `NS_Target x14`
- **Files (Unreal Assets)**: `AIRoamerDummyController`, `BT_RoamerDummy`, `BB_Dummy`, `BP_RoamerDummyCharacter`
- **Files (C++)**: `BaseDummyAIController.h/cpp`, `BaseDummyCharacterFixed.h/cpp` , `BTTask_FindRandomLocation.h/cpp`, `BTService_BatteryCheck.h/cpp`, `BTTask_PlayMontage.h/cpp`, `BatteryIndicatorComponent.h/cpp`

![](./Readme_Images/Gym_Behavior_Tree_01.png)

### Gym_BehaviorTree_02
Entity randomly chooses target to fire projectile at, process repeats as targets are shot.

- **Outliner**: `BP_GunnerDummy`, `NS_Target x5`
- **Files (Unreal Assets)**: `AIGunnerDummyController`, `BT_GunnerDummy`, `BB_GunnerDummy`, `BP_GunnerDummy`, `BP_Target`
- **Files (C++)**: `BTTask_FindAvailableTarget.h/cpp`, `BTService_SetAmmo.h/cpp`, `BTDecorator_CheckTagOnActor.h/cpp`, `BaseTarget.h/cpp`, `BaseWeaponComponent.h/cpp`, `BaseGunBullet.h/cpp`, `AnimNotify_Shoot.h/cpp`

![](./Readme_Images/Gym_Behavior_Tree_02.png)

### Gym_PerceptionSystem_01
Entity shoots at target once security camera registers perceivable object in its vision. Targets sit upon successful hit.

- **Outliner**: `BP_GunnerDummy`, `BP_RoamerDummyCharacter x3`, `BP_SecurityCam`
- **Files (Unreal Assets)**: `BP_SecurityCam`, `AISecurityCamController`
- **Files (C++)**: `BaseSecurityCamAIController.h/cpp`, `BaseSecurityCam.h/cpp`, `BaseDummyAIController.h/cpp`

![](./Readme_Images/Gym_PerceptionSystem_01.png)

### Gym_PerceptionSystem_02
Shows the ability to 'scramble' the perception stimuli source so the security camera can't see.

The scrambler delays the registering of itself as a perception stimuli source with a random delay between 4 and 6 seconds.

- **Outliner**: `BP_GunnerDummy`, `BP_Scrambler`, `BP_SecurityCam`
- **Files (Unreal Assets)**: `BP_Scrambler`

![](./Readme_Images/Gym_PerceptionSystem_02.png)

### Gym_EQS_01
Entity uses Environment Query System to find available targets to fire projectile at.

- **Outliner**: `BP_GunnerDummy`, `BP_Target x5`
- **Files (Unreal Assets)**: `AIEQSGunnerDummyController`, `BT_EQSGunnerDummy`, `EQS_FindTarget`

![](./Readme_Images/Gym_EQS_01.png)

### Gym_StateTree_01
Entity perceives sound within a range and investigates the source. Continues this process as sounds are emitted.

- **Outliner**: `BP_Guard`, `BP_NoiseEmitter x3`
- **Files (Unreal Assets)**: `ST_NoiseEmitter`, `STAI_Guard`, `STT_EmitNoise`, `AIGuardController`
- **Files (C++)**: `BaseGuardAIController.h/cpp`

![](./Readme_Images/Gym_StateTree_01.png)

### Gym_MassEntity_01
Uses MassEntity plugin to efficiently spawn multiple static dummy objects.

- **Outliner**: `MassSpawner`
- **Files (Unreal Assets)**: `ME_DebugVisualizationConfig`, `EQS_SpawnEntitiesOnGrid`

![](./Readme_Images/Gym_MassEntity_01.png)

### Gym_MassEntity_02
Uses MassEntity to spawn entities with adaptive level-of-detail. Spawned entities range in their animation (or lack there-of) depending on whether they are in appropriate camera view and distance.

- **Outliner**: `MassSpawner`
- **Files (Unreal Assets)**: `ME_AudienceConfig`, `EQS_SpawnEntitiesOnGrid_ZOffset`

![](./Readme_Images/Gym_MassEntity_02.png)

### Gym_SmartObject_01
Entity uses Environment Query System to move around level deciding when to fire projectiles. Randomly the firearm will malfunction, requiring the entity go to the workbench and repair it. The workbench is implemented using Unreal's SmartObject system.

- **Outliner**: `BP_Workbench`, `BP_TinkererDummyCharacter`
- **Files (Unreal Assets)**: `BT_Tinkerer`, `BB_Tinkerer`, `BP_Tinkerer`, `EQS_FindShootLocation`, `EQS_FindWorkbench`, `SOD_Workbench`, 
- **Files (C++)**: `BTTask_TossCoin.h/cpp`

![](./Readme_Images/Gym_SmartObject_01.png)