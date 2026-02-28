#include "NiagaraDummyImporter.h"

#include "NiagaraSystem.h"
#include "NiagaraSystemFactoryNew.h"

bool INiagaraDummyImporter::Import() {
	UNiagaraSystem* Asset = NewObject<UNiagaraSystem>(Package, UNiagaraSystem::StaticClass(), *AssetName, RF_Public | RF_Standalone);
	UNiagaraSystemFactoryNew::InitializeSystem(Asset, true);
	Asset->Modify();

	if (AssetData->HasTypedField<EJson::Object>("ExposedParameters")) {
		TSharedPtr<FJsonObject> ExposedParamStore = AssetData->GetField<EJson::Object>("ExposedParameters")->AsObject();

		if (ExposedParamStore->HasTypedField<EJson::Array>("UserParameterRedirects")) {
			TArray<TSharedPtr<FJsonValue>> UserParams = ExposedParamStore->GetArrayField("UserParameterRedirects");

			for (TSharedPtr<FJsonValue> ParamEntry : UserParams) {
				if (ParamEntry->Type != EJson::Object) continue;

				TSharedPtr<FJsonObject> Key = ParamEntry->AsObject()->GetObjectField("Key");
				TSharedPtr<FJsonObject> TypeDefVal = Key->GetObjectField("TypeDef");
				FString VariableName = Key->GetStringField("Name");

				TSharedPtr<FJsonObject> PathVal = TypeDefVal->GetObjectField("ClassStructOrEnum");

				const FString FullPath = GetFullPath(PathVal);
				UObject* UnderlyingType = StaticLoadObject(UObject::StaticClass(), nullptr, *FullPath);

				FNiagaraTypeDefinition TypeDef = FNiagaraTypeDefinition(UnderlyingType);

				FNiagaraVariable NewVariable = FNiagaraVariable(TypeDef, FName(VariableName));

				Asset->GetExposedParameters().AddParameter(NewVariable);
			}

		}
	}


	return OnAssetCreation(Asset);
}