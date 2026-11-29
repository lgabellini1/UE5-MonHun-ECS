#include "MonHunSettings.h"

const UMonHunSettings* UMonHunSettings::GetChecked()
{
	const auto* Settings = GetDefault<UMonHunSettings>();
	check(Settings);
	
	return Settings;
}
