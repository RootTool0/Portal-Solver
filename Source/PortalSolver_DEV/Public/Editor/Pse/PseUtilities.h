#pragma once

#include "Shared/structures.h"

inline FVector PseVector3ToFVector(PseVector3 Vector) { return FVector  (Vector.x, Vector.y, Vector.z); }
inline PseVector3 FVectorToPseVector3(FVector Vector) { return PseVector3(Vector.X, Vector.Y, Vector.Z); }

inline FQuat PseQuatToFQuat(PseQuat Quat) { return FQuat  (Quat.x, Quat.y, Quat.z, Quat.w); }
inline PseQuat FQuatToPseQuat(FQuat Quat) { return PseQuat(Quat.X, Quat.Y, Quat.Z, Quat.W); }

inline FTransform PseTransformToFTransform(PseTransform Transform) { return FTransform(PseQuatToFQuat(Transform.quat), PseVector3ToFVector(Transform.location), PseVector3ToFVector(Transform.scale)); }
inline PseTransform FTransformToPseTransform(FTransform Transform) { return PseTransform(FQuatToPseQuat(Transform.GetRotation()), FVectorToPseVector3(Transform.GetTranslation()), FVectorToPseVector3(Transform.GetScale3D())); }

#define RETURN_SUCCESS() \
	GPseCommandBuffer->Write(SlotIndex, FPseData::Create(PSE_RESULT_SUCCESS));

#define RETURN_SUCCESS_NAGATO_GUID() \
	GPseCommandBuffer->Write(SlotIndex, FPseData::Create(PSE_RESULT_SUCCESS).Set<0, PseGUID>(Nagat213oGUID));

#define RETURN_SUCCESS_DATA(Type, Data) \
	GPseCommandBuffer->Write(SlotIndex, FPseData::Create(PSE_RESULT_SUCCESS).Set<0, Type>(Data));

#define RETURN_ERROR(Error) \
	{ GPseCommandBuffer->Write(SlotIndex, FPseData::Create(Error)); break; }

#define GET_MESH(Offset) \
	if(static_cast<EPortalSolverMesh>(PseData.Get<Offset, PseMesh>()) >= EPortalSolverMesh::Count) RETURN_ERROR(PSE_RESULT_ERROR_ARRAY_INDEX_OUT_OF_RANGE) \
	const EPortalSolverMesh PortalSolverMesh = static_cast<EPortalSolverMesh>(PseData.Get<Offset, PseMesh>()); \

#define GET_MATERIAL(Offset) \
	if(static_cast<EPortalSolverMaterial>(PseData.Get<Offset, PseMaterial>()) >= EPortalSolverMaterial::Count) RETURN_ERROR(PSE_RESULT_ERROR_ARRAY_INDEX_OUT_OF_RANGE) \
	const EPortalSolverMaterial PortalSolverMaterial = static_cast<EPortalSolverMaterial>(PseData.Get<Offset, PseMaterial>()); \

#define GET_CLASS(Offset) \
	if(static_cast<EPortalSolverClass>(PseData.Get<Offset, PseClass>()) >= EPortalSolverClass::Count) RETURN_ERROR(PSE_RESULT_ERROR_ARRAY_INDEX_OUT_OF_RANGE) \
	const EPortalSolverClass PortalSolverClass = static_cast<EPortalSolverClass>(PseData.Get<Offset, PseClass>()); \

#define GET_GUID(Offset) \
	FNagatoGUID GUID = PseData.Get<Offset, PseGUID>(); \
	AActor* DynamicObject = nullptr; \
	if(TWeakObjectPtr<AActor>* DynamicObjectPtr = FNagatoStatics::DynamicObjects.Find(GUID)) DynamicObject = DynamicObjectPtr->Get(); \
	else RETURN_ERROR(PSE_RESULT_ERROR_GUID_NOT_FOUND) \
	if(!DynamicObject) RETURN_ERROR(PSE_RESULT_ERROR_GUID_NOT_FOUND)

#define CAST_DYNAMIC_MESH() \
	AStaticMeshActor* DynamicMesh = Cast<AStaticMeshActor>(DynamicObject); \
	if(!DynamicMesh) RETURN_ERROR(PSE_RESULT_ERROR_INVALID_OBJECT_TYPE)

#define CAST_ELEMENT() \
	ABaseElement* BaseElement = Cast<ABaseElement>(DynamicObject); \
	if(!BaseElement) RETURN_ERROR(PSE_RESULT_ERROR_INVALID_OBJECT_TYPE)
