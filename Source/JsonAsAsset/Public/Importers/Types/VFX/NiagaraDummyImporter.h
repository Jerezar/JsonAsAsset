#pragma once

#include "Importers/Constructor/Importer.h"

class INiagaraDummyImporter : public IImporter {
public:
	INiagaraDummyImporter(const FString& AssetName, const FString& FilePath, const TSharedPtr<FJsonObject>& JsonObject, UPackage* Package, UPackage* OutermostPkg, const TArray<TSharedPtr<FJsonValue>>& AllJsonObjects, UClass* AssetClass) :
		IImporter(AssetName, FilePath, JsonObject, Package, OutermostPkg, AllJsonObjects, AssetClass) {
	}

	virtual bool Import() override;
};

REGISTER_IMPORTER(INiagaraDummyImporter, {
	"NiagaraSystem"
	}, "Niagara System");