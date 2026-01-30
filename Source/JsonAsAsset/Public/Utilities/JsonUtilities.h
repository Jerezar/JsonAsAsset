/* Copyright JsonAsAsset Contributors 2024-2025 */

#pragma once

struct FExportData {
	FExportData(const FName Type, const FName Outer, const TSharedPtr<FJsonObject>& Json) {
		this->Type = Type;
		this->Outer = Outer;
		this->Json = Json.Get();
	}

	FExportData(const FString& Type, const FString& Outer, const TSharedPtr<FJsonObject>& Json) {
		this->Type = FName(Type);
		this->Outer = FName(Outer);
		this->Json = Json.Get();
	}

	FExportData(const FString& Type, const FString& Outer, FJsonObject* Json) {
		this->Type = FName(Type);
		this->Outer = FName(Outer);
		this->Json = Json;
	}

	FName Type;
	FName Outer;
	FJsonObject* Json;
};

struct FExportObjectPath {
	FExportObjectPath(const FString ObjectName, const FString ObjectPath) {
		FString _TypeName;
		FString _NamePath;
		FString _PackagePath;
		FString _ExportIndex;

		ObjectName.Split("'", &_TypeName, &_NamePath);
		_NamePath.Split("'", &_NamePath, nullptr);

		ObjectPath.Split(".", &_PackagePath, &_ExportIndex);

		Type = FName(_TypeName);
		NamePath = FName(_NamePath);
		Package = FName(_PackagePath);
		ExportIndex = _ExportIndex.Len() ? FCString::Atoi(*_ExportIndex) : -1;
	}

	static bool IsPath(const TSharedPtr<FJsonObject>& Json) {
		return Json->HasTypedField<EJson::String>("ObjectName") && Json->HasTypedField<EJson::String>("ObjectPath");
	}

	static bool IsPath(const TSharedPtr<FJsonValue>& JsonValue) {
		if (JsonValue->Type == EJson::Object) return FExportObjectPath::IsPath(JsonValue->AsObject());
		return false;
	}

	FName Type;
	FName NamePath;

	FName Package;
	int ExportIndex;
};

/* Conversion Functions ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
inline FVector ObjectToVector(const FJsonObject* Object) {
	return FVector(Object->GetNumberField(TEXT("X")), Object->GetNumberField(TEXT("Y")), Object->GetNumberField(TEXT("Z")));
}

#if ENGINE_UE5
inline FVector3f ObjectToVector3F(const FJsonObject* Object) {
	return FVector3f(Object->GetNumberField(TEXT("X")), Object->GetNumberField(TEXT("Y")), Object->GetNumberField(TEXT("Z")));
}
#else

inline FVector ObjectToVector3F(const FJsonObject* Object) {
	return FVector(Object->GetNumberField(TEXT("X")), Object->GetNumberField(TEXT("Y")), Object->GetNumberField(TEXT("Z")));
}
#endif

inline FRotator ObjectToRotator(const FJsonObject* Object) {
	return FRotator(Object->GetNumberField(TEXT("Pitch")), Object->GetNumberField(TEXT("Yaw")), Object->GetNumberField(TEXT("Roll")));
}

inline FLinearColor ObjectToLinearColor(const FJsonObject* Object) {
	return FLinearColor(Object->GetNumberField(TEXT("R")), Object->GetNumberField(TEXT("G")), Object->GetNumberField(TEXT("B")), Object->GetNumberField(TEXT("A")));
}

inline FRichCurveKey ObjectToRichCurveKey(const TSharedPtr<FJsonObject>& Object) {
	const FString InterpMode = Object->GetStringField(TEXT("InterpMode"));
	
	return FRichCurveKey(Object->GetNumberField(TEXT("Time")), Object->GetNumberField(TEXT("Value")), Object->GetNumberField(TEXT("ArriveTangent")), Object->GetNumberField(TEXT("LeaveTangent")), static_cast<ERichCurveInterpMode>(StaticEnum<ERichCurveInterpMode>()->GetValueByNameString(InterpMode)));
}

inline void GetFlagProperty(const TSharedPtr<FJsonObject>& Object, const FString &FieldName, TArray<FString>& OutArray) {

	if (!Object->HasField(FieldName)) {
		return;
	}

	FString FlagField = Object->GetStringField(FieldName);
	FString FlagDelim = " | ";


	FlagField.ParseIntoArray(OutArray, *FlagDelim, false);
	return;
}
