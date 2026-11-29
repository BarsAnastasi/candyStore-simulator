#pragma once

#include <string>
#include <string_view>

// Интерфейс-контракт: объект можно упаковать и выдать навынос
class IDeliverable
{
public:
	virtual ~IDeliverable() noexcept = default;

	virtual void PackForTakeaway(std::string_view customerName) = 0;
	virtual bool IsReadyForDelivery() const = 0;
};
