#ifndef PROTOCOL_HPP
#define PROTOCOL_HPP

#include <QLatin1String>

namespace fenmu::proto {
	constexpr QLatin1String FieldType{"type"};
	constexpr QLatin1String FieldMessage{"message"};
	constexpr QLatin1String FieldVerb{"verb"};

	constexpr QLatin1String TypeStatus{"status"};
	constexpr QLatin1String TypeError{"error"};
	constexpr QLatin1String TypeDone{"done"};
} // namespace fenmu::proto

#endif
