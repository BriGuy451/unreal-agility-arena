# AI Directed Study Unreal Agility Arena
This collection of individual projects from the book `AI in Unreal Engine 5` was done by Brian Simmons in the Fall 2026 semester. This README explains how this repository is structured, useful information to run project, and brief overview of chapters.

## Repository Information
- Unreal Engine Version: `5.7.4`
- C++ project and not a blueprint project. 
- Tracks progression of each chapters starting from Ch. 8 to Ch. 14 (this is where the book focuses on C++, requiring C++ only project)
- Branches for chapters are labeled `chapter<#>-start` and `chapter<#>-end`, where the hashtag correlates to the chapter number.
- C++ development in Unreal is resource intensive, especially on memory. My specs were `CPU: Intel i9`, `Mem: 32GB`, `GPU: Nvidia 2070 Super`, `Storage: 2TB`. Often my memory was approximately 80% to 90% utilized. I used jetbrains Rider IDE for all of my development after testing VSCode and Visual Studio. Rider IDE is free for non-commercial use and I recommend using it as it has extremely good Unreal Engine support, jetbrains also provides free IDE's for students.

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