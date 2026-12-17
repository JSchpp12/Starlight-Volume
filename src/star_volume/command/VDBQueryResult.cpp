#include "star_volume/command/VDBQueryResult.hpp"

#include <utility>

namespace star::volume::command
{
VDBQueryResult::operator bool() const noexcept
{
    return std::holds_alternative<VDBRegistrationView>(m_result);
}

bool VDBQueryResult::operator!() const noexcept
{
    return !std::holds_alternative<VDBRegistrationView>(m_result);
}

const VDBServiceException &VDBQueryResult::error() const noexcept
{
    assert(!*this && "VDBQueryResult::error() on a successful lookup");
    static const VDBServiceException neverFulfilled{"VDB lookup was never fulfilled"};
    if (const VDBServiceException *failure = std::get_if<VDBServiceException>(&m_result))
        return *failure;
    return neverFulfilled;
}

bool VDBQueryResult::empty() const noexcept
{
    assert(static_cast<bool>(*this) && "VDBQueryResult::empty() on a failed lookup");
    return entries().empty();
}

std::size_t VDBQueryResult::size() const noexcept
{
    assert(static_cast<bool>(*this) && "VDBQueryResult::size() on a failed lookup");
    return entries().size();
}

const VDBRegistration &VDBQueryResult::front() const noexcept
{
    assert(static_cast<bool>(*this) && !empty() && "VDBQueryResult::front() on an empty lookup");
    return entries()[0];
}

const VDBRegistration &VDBQueryResult::at(std::size_t index) const noexcept
{
    assert(static_cast<bool>(*this) && "VDBQueryResult::at() on a failed lookup");
    assert(index < entries().size() && "VDBQueryResult::at() index out of range");
    return entries()[index];
}

const VDBRegistrationView &VDBQueryResult::entries() const noexcept
{
    return std::get<VDBRegistrationView>(m_result);
}

void VDBQueryResult::set(VDBLookupResult result)
{
    if (result.has_value())
        m_result = *std::move(result);
    else
        m_result = std::move(result.error());
}
} // namespace star::volume::command
