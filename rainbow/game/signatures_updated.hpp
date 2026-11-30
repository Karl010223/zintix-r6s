// ============================================================================
// Rainbow Six Siege — Verified Signatures
// Synchronized with R6S_Offset_Documentation.md
// ============================================================================

#pragma once

#define SIG_GameManager_RegFunc "48 83 EC 28 44 8B 1D ?? ?? ?? ?? 8B 15 ?? ?? ?? ?? 65 48 8B 04 25 ?? ?? ?? ?? 48 8B 04 D0 44 3B 98 ?? ?? ?? ?? 7E ?? 48 8D 0D ?? ?? ?? ?? E8 ?? ?? ?? ?? 83 3D ?? ?? ?? ?? ?? 75 ?? 48 B8 B2 35 B4 9F 79 71 00 00"
#define SIG_GameManager_OffTable "48 8D 05 ?? ?? ?? ?? 48 89 05 ?? ?? ?? ?? E8 27 4B 11"
#define SIG_Skeleton_GlobalTable "4C 8B 2D ?? ?? ?? ?? 80 B9 44 03 00 00 00"
#define SIG_Skeleton_CacheFunc "4C 8D B1 ?? ?? ?? ?? 48 8B 91 C0 02 00 00 48 8B 92 B8 00 00 00"
#define SIG_Camera_AES_Decryptor "41 55 55 41 56 41 57 41 54 53 48 83 EC 28 49 89 CF"
#define SIG_Entity_Count "8B 81 8C 83 00 00 85 C0"
#define SIG_Entity_Array "48 8D 81 ?? ?? ?? ?? 48 8B"
#define SIG_EntityList "48 8B 87 ?? ?? ?? ?? 48 85 C0 74 ?? 48 8B"
#define SIG_Entity_Health "F3 0F 10 ?? 94 00 00 00 F3 0F 10 ?? 98 00 00 00"
#define SIG_Entity_MaxHealth "F3 0F 10 ?? 98 00 00 00 F3 0F 59"
#define SIG_Entity_Position "F3 0F 10 ?? 60 01 00 00 F3 0F 10 ?? 64 01 00 00"
#define SIG_Entity_Name "48 8D 91 ?? ?? ?? ?? 48 8D 4C 24"
#define SIG_Entity_IsAlive "80 BB 33 01 00 00"
#define SIG_Entity_TeamId "8B 81 10 1F 00 00"
#define SIG_Entity_SkeletonComp "48 8B 8B ?? ?? ?? ?? 48 85 C9 74 ?? E8 ?? ?? ?? ?? 48 8B"
#define SIG_Skel_Instance "48 8B ?? B8 00 00 00 48 89 ?? 20 02 00 00"
#define SIG_Entity_CachedBones "48 89 ?? 20 02 00 00 48 8B"
#define SIG_Skel_BoneCount "48 8B ?? C0 02 00 00 44 0F B6 4A 40"
#define SIG_Skel_BoneFlag "48 8B ?? C0 02 00 00 44 0F B6 8A 80 00 00 00"
#define SIG_Entity_BoneCount "44 88 89 18 02 00 00"
#define SIG_Bone_TransformStride "48 83 C0 18 48 3B C2 75"
#define SIG_Camera_FovX "F3 0F 10 63 7C F3 0F 10 8B 80 00 00 00"
#define SIG_Camera_ViewRight "F3 0F 10 8B 80 00 00 00 F3 0F 10 93 84 00 00 00"
#define SIG_Camera_ViewUp "F3 0F 10 9B 90 00 00 00 66 44 0F 6E 8B 94 00 00 00"
#define SIG_Camera_Field2C "F3 0F 10 ?? 7C F3 0F 10 ?? 2C"
#define SIG_Camera_Field54 "F3 0F 10 ?? 2C F3 0F 10 ?? 54"
