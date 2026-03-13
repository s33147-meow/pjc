#include <limits>
#include <map>

template <typename T> size_t firstMapId(const std::map<size_t, T>& map) {
	size_t first = std::numeric_limits<size_t>::max();
	for (size_t i = map.size(); i < std::numeric_limits<size_t>::max(); i++) {
		if (map.contains(i))
			continue;
		first = i;
		break;
	}

	if (first == std::numeric_limits<size_t>::max()) {
		for (size_t i = map.size() - 1; i >= 0; i--) {
			if (map.contains(i))
				continue;
			first = i;
			break;
		}
	}

	if (first == std::numeric_limits<size_t>::max())
		throw 0;

	return first;
}