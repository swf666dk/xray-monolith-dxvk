// Minimal crypto stubs for Linux single-player bring-up.
// Online stats/DSA signing are not used by the offline game.
#include "../3rd party/crypto/crypto.h"
#include <cstring>

namespace crypto
{
    void xr_crypto_init()
    {
    }

    xr_dsa::xr_dsa(u8 const*, u8 const*, u8 const*)
        : m_dsa(nullptr)
    {
    }
    xr_dsa::~xr_dsa() = default;

    shared_str const xr_dsa::sign(private_key_t const&, u8 const*, u32 const)
    {
        return shared_str("00000000");
    }

    bool xr_dsa::verify(public_key_t const&, u8 const*, u32 const, shared_str const&)
    {
        return false;
    }

    xr_sha256::xr_sha256()
        : m_data_src(nullptr), m_data_size(0), m_sha_ctx(nullptr)
    {
        std::memset(m_result, 0, sizeof(m_result));
    }
    xr_sha256::~xr_sha256() = default;

    void xr_sha256::start_calculate(u8 const* data, u32 data_size)
    {
        m_data_src = data;
        m_data_size = data_size;
        std::memset(m_result, 0, sizeof(m_result));
    }

    bool xr_sha256::continue_calculate()
    {
        if (m_data_src && m_data_size)
        {
            for (u32 i = 0; i < m_data_size; ++i)
                m_result[i % digest_length] ^= m_data_src[i];
        }
        m_data_src = nullptr;
        m_data_size = 0;
        return true;
    }
} // namespace crypto
