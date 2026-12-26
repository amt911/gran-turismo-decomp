// Functions that share the helpers of this file.
#include "gt/functions/0891.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Clears one 0x48-byte record to zero; returns the low word of memset (the record address).
static u32 clear_record_463(Game &game, u32 record) {
    return static_cast<u32>(gt_libc_memset(game, record, 0u, 0x48u));
}

} // namespace

// When category (a0) is 1 and id (a1) is 0xFFFF, fills the table of 0x48-byte records from 0x08CF213C on with their default
// values. The two records at 0x08CF27B4 are only set; each of the others is cleared first and then set field by field.
GT_FUNCTION(0x0891CA34u, func_0891CA34, Word, (Game &game, u32 category, u32 id)) {
    Frame frame(game, 0x60u);
    u32 left = 0u;
    if (category != 1u) {
        return 1u;
    }
    if (id != 0xFFFFu) {
        return 0xFFFFu;
    }

    {
        const u32 record = 0x08CF27B4u;
        put(game, record, 0u);
        put_float(game, record + 0x04u, 2.0f);
        put_float(game, record + 0x08u, 5.0f);
        put(game, record + 0x0Cu, 0u);
        put_float(game, record + 0x10u, 210.0f);
        put(game, record + 0x14u, 0u);
        put_float(game, record + 0x18u, 50.0f);
        put(game, record + 0x1Cu, 0u);
        put_float(game, record + 0x20u, 0.5f);
        put_float(game, record + 0x24u, 5.0f);
        put(game, record + 0x28u, 0u);
        put_float(game, record + 0x2Cu, 210.0f);
        put(game, record + 0x30u, 0u);
        put_float(game, record + 0x34u, 50.0f);
        put(game, record + 0x38u, 0u);
        put_float(game, record + 0x3Cu, 0.5f);
        put_float(game, record + 0x40u, 5.0f);
        put(game, record + 0x44u, 0u);
        put_float(game, record + 0x48u, -30.0f);
        put(game, record + 0x4Cu, 0u);
        put_float(game, record + 0x50u, 50.0f);
        put(game, record + 0x54u, 0u);
        put_float(game, record + 0x58u, 0.5f);
        put_float(game, record + 0x5Cu, 5.0f);
        put(game, record + 0x60u, 0u);
        put_float(game, record + 0x64u, 150.0f);
        put(game, record + 0x68u, 0u);
        put_float(game, record + 0x6Cu, 50.0f);
        put(game, record + 0x70u, 0u);
        put_float(game, record + 0x74u, 0.5f);
        put_float(game, record + 0x78u, 5.0f);
        put(game, record + 0x7Cu, 0u);
        put_float(game, record + 0x80u, 30.0f);
        put(game, record + 0x84u, 0u);
        put_float(game, record + 0x88u, 50.0f);
    }
    {
        const u32 record = 0x08CF26DCu;
        clear_record_463(game, record);
        put(game, record, 0u);
        put_float(game, record + 0x04u, 1.489964f);
        put_float(game, record + 0x08u, -4.660351f);
        put(game, record + 0x0Cu, 0u);
        put_float(game, record + 0x10u, 0.040741f);
        put_float(game, record + 0x14u, -0.184883f);
        put_float(game, record + 0x1Cu, 32.88019f);
        put(game, record + 0x20u, 0u);
        put_float(game, record + 0x24u, 0.777221f);
        put_float(game, record + 0x28u, -4.626381f);
        put(game, record + 0x2Cu, 0u);
        put_float(game, record + 0x30u, 0.542418f);
        put_float(game, record + 0x34u, -0.015123f);
        put_float(game, record + 0x3Cu, 35.96875f);
        put_float(game, record + 0x44u, 1000.0f);
    }
    {
        const u32 record = 0x08CF2724u;
        clear_record_463(game, record);
        put_float(game, record, 1.783421f);
        put_float(game, record + 0x04u, 0.840538f);
        put_float(game, record + 0x08u, 4.682507f);
        put(game, record + 0x0Cu, 0u);
        put_float(game, record + 0x10u, 0.6f);
        put(game, record + 0x14u, 0u);
        put_float(game, record + 0x18u, -12.752778f);
        put_float(game, record + 0x1Cu, 35.552105f);
        put_float(game, record + 0x20u, 2.298291f);
        put_float(game, record + 0x24u, 1.151262f);
        put_float(game, record + 0x28u, 4.317035f);
        put_float(game, record + 0x2Cu, -0.119719f);
        put_float(game, record + 0x30u, 0.512099f);
        put_float(game, record + 0x34u, 0.081613f);
        put_float(game, record + 0x38u, -8.44663f);
        put_float(game, record + 0x3Cu, 35.57034f);
        put(game, record + 0x40u, 2u);
        put_float(game, record + 0x44u, 1000.0f);
    }
    {
        const u32 record = 0x08CF276Cu;
        clear_record_463(game, record);
        put_float(game, record, -1.648354f);
        put_float(game, record + 0x04u, 1.083921f);
        put_float(game, record + 0x08u, -3.17312f);
        put_float(game, record + 0x0Cu, 0.211868f);
        put_float(game, record + 0x10u, 0.065438f);
        put_float(game, record + 0x14u, -0.330133f);
        put_float(game, record + 0x18u, 0.040286f);
        put_float(game, record + 0x1Cu, 60.268234f);
        put_float(game, record + 0x20u, -1.225788f);
        put_float(game, record + 0x24u, 0.781785f);
        put_float(game, record + 0x28u, -3.38608f);
        put_float(game, record + 0x2Cu, 0.339754f);
        put_float(game, record + 0x30u, 0.11955f);
        put_float(game, record + 0x34u, -0.27307f);
        put_float(game, record + 0x38u, 0.040286f);
        put_float(game, record + 0x3Cu, 60.268234f);
        put(game, record + 0x40u, 2u);
        put_float(game, record + 0x44u, 1000.0f);
    }
    {
        const u32 record = 0x08CF2604u;
        clear_record_463(game, record);
        put_float(game, record, -2.638137f);
        put_float(game, record + 0x04u, 1.330914f);
        put_float(game, record + 0x08u, -4.376019f);
        put_float(game, record + 0x0Cu, 0.207957f);
        put_float(game, record + 0x10u, 0.2353f);
        put_float(game, record + 0x14u, -0.239689f);
        put_float(game, record + 0x1Cu, 37.903637f);
        put_float(game, record + 0x20u, -1.245474f);
        put_float(game, record + 0x24u, 0.929798f);
        put_float(game, record + 0x28u, -4.747168f);
        put_float(game, record + 0x2Cu, 0.10999f);
        put_float(game, record + 0x30u, 0.274029f);
        put_float(game, record + 0x34u, -0.077706f);
        put_float(game, record + 0x38u, -1.750207f);
        put_float(game, record + 0x3Cu, 37.903637f);
        put_float(game, record + 0x44u, 1000.0f);
    }
    {
        const u32 record = 0x08CF264Cu;
        clear_record_463(game, record);
        put_float(game, record, 3.403111f);
        put_float(game, record + 0x04u, 3.602166f);
        put_float(game, record + 0x08u, -1.583388f);
        put_float(game, record + 0x0Cu, 0.030444f);
        put_float(game, record + 0x10u, 0.474497f);
        put_float(game, record + 0x14u, -0.211239f);
        put_float(game, record + 0x18u, 1.432392f);
        put_float(game, record + 0x1Cu, 39.333252f);
        put_float(game, record + 0x20u, 4.112437f);
        put_float(game, record + 0x24u, 2.66542f);
        put_float(game, record + 0x28u, -1.386789f);
        put_float(game, record + 0x2Cu, 0.031189f);
        put_float(game, record + 0x30u, 0.441561f);
        put_float(game, record + 0x34u, -0.187682f);
        put_float(game, record + 0x38u, -2.86479f);
        put_float(game, record + 0x3Cu, 37.16657f);
        put(game, record + 0x40u, 2u);
        put_float(game, record + 0x44u, 1000.0f);
    }
    {
        const u32 record = 0x08CF2694u;
        clear_record_463(game, record);
        put_float(game, record, -2.436975f);
        put_float(game, record + 0x04u, 0.786311f);
        put_float(game, record + 0x08u, 4.355781f);
        put_float(game, record + 0x0Cu, 0.2643f);
        put_float(game, record + 0x10u, 0.475088f);
        put_float(game, record + 0x14u, 0.180295f);
        put_float(game, record + 0x1Cu, 31.757797f);
        put_float(game, record + 0x20u, -1.440358f);
        put_float(game, record + 0x24u, 1.176606f);
        put_float(game, record + 0x28u, 5.135673f);
        put_float(game, record + 0x2Cu, 0.296866f);
        put_float(game, record + 0x30u, 0.47592f);
        put_float(game, record + 0x34u, 0.12016f);
        put_float(game, record + 0x3Cu, 31.757797f);
        put(game, record + 0x40u, 2u);
        put_float(game, record + 0x44u, 1000.0f);
    }
    {
        const u32 record = 0x08CF252Cu;
        clear_record_463(game, record);
        put_float(game, record, -2.363279f);
        put_float(game, record + 0x04u, 0.410214f);
        put_float(game, record + 0x08u, -2.558431f);
        put_float(game, record + 0x0Cu, 0.2446f);
        put_float(game, record + 0x10u, 0.656491f);
        put_float(game, record + 0x14u, -0.286949f);
        put_float(game, record + 0x18u, -2.7305f);
        put_float(game, record + 0x1Cu, 45.94789f);
        put_float(game, record + 0x20u, -2.219689f);
        put_float(game, record + 0x24u, 1.16434f);
        put_float(game, record + 0x28u, -3.213336f);
        put_float(game, record + 0x2Cu, 0.265967f);
        put_float(game, record + 0x30u, 0.278258f);
        put_float(game, record + 0x34u, -0.327922f);
        put_float(game, record + 0x38u, -3.661557f);
        put_float(game, record + 0x3Cu, 45.94789f);
        put_float(game, record + 0x44u, 1000.0f);
    }
    {
        const u32 record = 0x08CF2574u;
        clear_record_463(game, record);
        put_float(game, record, 2.607667f);
        put_float(game, record + 0x04u, 1.363558f);
        put_float(game, record + 0x08u, 3.675327f);
        put_float(game, record + 0x0Cu, -0.281949f);
        put_float(game, record + 0x10u, 0.434543f);
        put_float(game, record + 0x14u, 0.285706f);
        put_float(game, record + 0x18u, -6.016057f);
        put_float(game, record + 0x1Cu, 41.99994f);
        put_float(game, record + 0x20u, 3.151751f);
        put_float(game, record + 0x24u, 1.112176f);
        put_float(game, record + 0x28u, 3.264341f);
        put_float(game, record + 0x2Cu, -0.251782f);
        put_float(game, record + 0x30u, 0.578075f);
        put_float(game, record + 0x34u, 0.292275f);
        put_float(game, record + 0x38u, -7.161973f);
        put_float(game, record + 0x3Cu, 39.999924f);
        put(game, record + 0x40u, 2u);
        put_float(game, record + 0x44u, 1000.0f);
    }
    {
        const u32 record = 0x08CF25BCu;
        clear_record_463(game, record);
        put_float(game, record, -0.847517f);
        put_float(game, record + 0x04u, 1.153394f);
        put_float(game, record + 0x08u, -4.268503f);
        put_float(game, record + 0x0Cu, -0.102927f);
        put_float(game, record + 0x10u, 0.238352f);
        put_float(game, record + 0x14u, -0.060427f);
        put_float(game, record + 0x18u, -11.642683f);
        put_float(game, record + 0x1Cu, 52.148445f);
        put_float(game, record + 0x20u, -1.146966f);
        put_float(game, record + 0x24u, 1.18757f);
        put_float(game, record + 0x28u, -3.717016f);
        put_float(game, record + 0x2Cu, -0.103541f);
        put_float(game, record + 0x30u, 0.161336f);
        put_float(game, record + 0x34u, -0.094444f);
        put_float(game, record + 0x38u, -11.642683f);
        put_float(game, record + 0x3Cu, 47.21097f);
        put(game, record + 0x40u, 2u);
        put_float(game, record + 0x44u, 1000.0f);
    }
    {
        const u32 record = 0x08CF2454u;
        clear_record_463(game, record);
        put_float(game, record, -1.265409f);
        put_float(game, record + 0x04u, 1.5353f);
        put_float(game, record + 0x08u, -3.341447f);
        put_float(game, record + 0x0Cu, 0.378133f);
        put_float(game, record + 0x10u, 0.405611f);
        put_float(game, record + 0x14u, -0.274213f);
        put_float(game, record + 0x1Cu, 56.359406f);
        put_float(game, record + 0x20u, -1.411863f);
        put_float(game, record + 0x24u, 0.595205f);
        put_float(game, record + 0x28u, -3.60586f);
        put_float(game, record + 0x2Cu, 0.407602f);
        put_float(game, record + 0x30u, 0.569375f);
        put_float(game, record + 0x34u, -0.219216f);
        put_float(game, record + 0x3Cu, 56.359406f);
        put_float(game, record + 0x44u, 1000.0f);
    }
    {
        const u32 record = 0x08CF249Cu;
        clear_record_463(game, record);
        put_float(game, record, -2.321081f);
        put_float(game, record + 0x04u, 2.919583f);
        put_float(game, record + 0x08u, 2.05786f);
        put_float(game, record + 0x0Cu, 0.005448f);
        put_float(game, record + 0x10u, 0.367868f);
        put_float(game, record + 0x14u, 0.355366f);
        put_float(game, record + 0x1Cu, 47.66665f);
        put_float(game, record + 0x20u, -1.829068f);
        put_float(game, record + 0x24u, 3.562193f);
        put_float(game, record + 0x28u, 1.697818f);
        put_float(game, record + 0x2Cu, -0.032869f);
        put_float(game, record + 0x30u, 0.420782f);
        put_float(game, record + 0x34u, 0.383406f);
        put_float(game, record + 0x3Cu, 47.66665f);
        put(game, record + 0x40u, 2u);
        put_float(game, record + 0x44u, 1000.0f);
    }
    {
        const u32 record = 0x08CF24E4u;
        clear_record_463(game, record);
        put_float(game, record, 1.16828f);
        put_float(game, record + 0x04u, 0.80881f);
        put_float(game, record + 0x08u, -4.244623f);
        put_float(game, record + 0x0Cu, -0.656176f);
        put_float(game, record + 0x10u, 0.592197f);
        put_float(game, record + 0x14u, -0.304249f);
        put_float(game, record + 0x1Cu, 50.0f);
        put_float(game, record + 0x20u, 0.909938f);
        put_float(game, record + 0x24u, 0.778138f);
        put_float(game, record + 0x28u, -3.686668f);
        put_float(game, record + 0x2Cu, -0.656176f);
        put_float(game, record + 0x30u, 0.592197f);
        put_float(game, record + 0x34u, -0.304249f);
        put_float(game, record + 0x3Cu, 50.0f);
        put(game, record + 0x40u, 2u);
        put_float(game, record + 0x44u, 1000.0f);
    }
    {
        const u32 record = 0x08CF237Cu;
        clear_record_463(game, record);
        put_float(game, record, -1.891676f);
        put_float(game, record + 0x04u, 0.951335f);
        put_float(game, record + 0x08u, -3.158058f);
        put_float(game, record + 0x0Cu, 0.076192f);
        put_float(game, record + 0x10u, 0.263175f);
        put_float(game, record + 0x14u, -0.125892f);
        put_float(game, record + 0x18u, -9.968574f);
        put_float(game, record + 0x1Cu, 49.99225f);
        put_float(game, record + 0x20u, -1.424987f);
        put_float(game, record + 0x24u, 0.685509f);
        put_float(game, record + 0x28u, -3.808051f);
        put_float(game, record + 0x2Cu, 0.081894f);
        put_float(game, record + 0x30u, 0.480496f);
        put_float(game, record + 0x34u, -0.039244f);
        put_float(game, record + 0x38u, -8.862946f);
        put_float(game, record + 0x3Cu, 45.708393f);
        put_float(game, record + 0x44u, 1000.0f);
    }
    {
        const u32 record = 0x08CF23C4u;
        clear_record_463(game, record);
        put_float(game, record, -0.877807f);
        put_float(game, record + 0x04u, 1.400211f);
        put_float(game, record + 0x08u, 4.657006f);
        put_float(game, record + 0x0Cu, 0.657273f);
        put_float(game, record + 0x10u, 0.548255f);
        put_float(game, record + 0x14u, 0.238317f);
        put_float(game, record + 0x18u, -5.362527f);
        put_float(game, record + 0x1Cu, 49.83857f);
        put_float(game, record + 0x20u, 2.298291f);
        put_float(game, record + 0x24u, 1.151262f);
        put_float(game, record + 0x28u, 4.317035f);
        put_float(game, record + 0x2Cu, -0.119719f);
        put_float(game, record + 0x30u, 0.512099f);
        put_float(game, record + 0x34u, 0.081613f);
        put_float(game, record + 0x38u, -8.44663f);
        put_float(game, record + 0x3Cu, 35.57034f);
        put_float(game, record + 0x44u, 1000.0f);
    }
    {
        const u32 record = 0x08CF240Cu;
        clear_record_463(game, record);
        put_float(game, record, -2.258685f);
        put_float(game, record + 0x04u, 0.537613f);
        put_float(game, record + 0x08u, 2.852137f);
        put_float(game, record + 0x0Cu, 0.015522f);
        put_float(game, record + 0x10u, 0.547278f);
        put_float(game, record + 0x14u, 0.012251f);
        put_float(game, record + 0x18u, 0.264097f);
        put_float(game, record + 0x1Cu, 56.927082f);
        put_float(game, record + 0x20u, -2.258685f);
        put_float(game, record + 0x24u, 0.537613f);
        put_float(game, record + 0x28u, 2.852137f);
        put_float(game, record + 0x2Cu, 0.015522f);
        put_float(game, record + 0x30u, 0.547278f);
        put_float(game, record + 0x34u, 0.012251f);
        put_float(game, record + 0x38u, 0.264097f);
        put_float(game, record + 0x3Cu, 56.927082f);
        put_float(game, record + 0x44u, 1000.0f);
    }
    {
        const u32 record = 0x08CF22A4u;
        clear_record_463(game, record);
        put_float(game, record, -0.737239f);
        put_float(game, record + 0x04u, 1.020817f);
        put_float(game, record + 0x08u, -4.596376f);
        put_float(game, record + 0x0Cu, 0.415346f);
        put_float(game, record + 0x10u, 0.413697f);
        put_float(game, record + 0x14u, -0.132584f);
        put_float(game, record + 0x18u, -4.297183f);
        put_float(game, record + 0x1Cu, 50.0f);
        put_float(game, record + 0x20u, -0.588517f);
        put_float(game, record + 0x24u, 0.942478f);
        put_float(game, record + 0x28u, -4.020401f);
        put_float(game, record + 0x2Cu, 0.415346f);
        put_float(game, record + 0x30u, 0.413697f);
        put_float(game, record + 0x34u, -0.132584f);
        put_float(game, record + 0x38u, -4.297183f);
        put_float(game, record + 0x3Cu, 50.0f);
        put_float(game, record + 0x44u, 1000.0f);
    }
    {
        const u32 record = 0x08CF22ECu;
        clear_record_463(game, record);
        put_float(game, record, -0.933248f);
        put_float(game, record + 0x04u, 1.280303f);
        put_float(game, record + 0x08u, -3.62117f);
        put_float(game, record + 0x0Cu, 0.330516f);
        put_float(game, record + 0x10u, 0.153646f);
        put_float(game, record + 0x14u, -0.275125f);
        put_float(game, record + 0x18u, -0.286478f);
        put_float(game, record + 0x1Cu, 50.0f);
        put_float(game, record + 0x20u, 0.443006f);
        put_float(game, record + 0x24u, 1.100569f);
        put_float(game, record + 0x28u, -3.870442f);
        put_float(game, record + 0x2Cu, -0.225113f);
        put_float(game, record + 0x30u, 0.213831f);
        put_float(game, record + 0x34u, -0.131822f);
        put_float(game, record + 0x38u, -7.73493f);
        put_float(game, record + 0x3Cu, 50.0f);
        put_float(game, record + 0x44u, 1000.0f);
    }
    {
        const u32 record = 0x08CF2334u;
        clear_record_463(game, record);
        put_float(game, record, 0.22645f);
        put_float(game, record + 0x04u, 1.910654f);
        put_float(game, record + 0x08u, 3.880853f);
        put_float(game, record + 0x0Cu, -0.135533f);
        put_float(game, record + 0x10u, 0.565729f);
        put_float(game, record + 0x14u, 0.024675f);
        put_float(game, record + 0x18u, -8.880845f);
        put_float(game, record + 0x1Cu, 50.0f);
        put_float(game, record + 0x20u, 0.22645f);
        put_float(game, record + 0x24u, 1.910654f);
        put_float(game, record + 0x28u, 3.880853f);
        put_float(game, record + 0x2Cu, -0.135533f);
        put_float(game, record + 0x30u, 0.565729f);
        put_float(game, record + 0x34u, 0.024675f);
        put_float(game, record + 0x38u, -8.880845f);
        put_float(game, record + 0x3Cu, 50.0f);
        put_float(game, record + 0x44u, 1000.0f);
    }
    {
        const u32 record = 0x08CF225Cu;
        // The one record cleared through the pointer at 0x08CB6068; its fields are set at the fixed address.
        clear_record_463(game, word(game, 0x08CB6068u));
        put_float(game, record, -2.064677f);
        put_float(game, record + 0x04u, 1.551642f);
        put_float(game, record + 0x08u, -4.316094f);
        put_float(game, record + 0x0Cu, 0.167407f);
        put_float(game, record + 0x10u, 0.24985f);
        put_float(game, record + 0x14u, -0.201601f);
        put_float(game, record + 0x1Cu, 40.94532f);
        put_float(game, record + 0x20u, -2.823222f);
        put_float(game, record + 0x24u, 0.971047f);
        put_float(game, record + 0x28u, 4.131653f);
        put_float(game, record + 0x2Cu, 0.013452f);
        put_float(game, record + 0x30u, 0.719548f);
        put_float(game, record + 0x34u, 0.001959f);
        put_float(game, record + 0x38u, -5.223763f);
        put_float(game, record + 0x3Cu, 45.427135f);
        put_float(game, record + 0x44u, 1000.0f);
    }
    {
        const u32 record = 0x08CF213Cu;
        clear_record_463(game, record);
        put_float(game, record, -2.232266f);
        put_float(game, record + 0x04u, 0.706658f);
        put_float(game, record + 0x08u, -3.432609f);
        put_float(game, record + 0x0Cu, 0.621862f);
        put_float(game, record + 0x10u, 0.420702f);
        put_float(game, record + 0x14u, -0.658214f);
        put_float(game, record + 0x18u, -10.237144f);
        put_float(game, record + 0x1Cu, 40.9349f);
        put_float(game, record + 0x20u, -2.232266f);
        put_float(game, record + 0x24u, 0.706658f);
        put_float(game, record + 0x28u, -3.432609f);
        put_float(game, record + 0x2Cu, 0.621862f);
        put_float(game, record + 0x30u, 0.420702f);
        put_float(game, record + 0x34u, -0.658214f);
        put_float(game, record + 0x38u, -10.237144f);
        put_float(game, record + 0x3Cu, 40.9349f);
        put_float(game, record + 0x44u, 1000.0f);
    }
    {
        const u32 record = 0x08CF2184u;
        clear_record_463(game, record);
        put_float(game, record, -0.566145f);
        put_float(game, record + 0x04u, 0.760342f);
        put_float(game, record + 0x08u, -4.130772f);
        put_float(game, record + 0x0Cu, 0.531177f);
        put_float(game, record + 0x10u, 0.601405f);
        put_float(game, record + 0x14u, -0.146227f);
        put_float(game, record + 0x1Cu, 50.0f);
        put_float(game, record + 0x20u, -0.703702f);
        put_float(game, record + 0x24u, 0.661056f);
        put_float(game, record + 0x28u, -3.079063f);
        put_float(game, record + 0x2Cu, 0.636517f);
        put_float(game, record + 0x30u, 0.601405f);
        put_float(game, record + 0x34u, -0.307797f);
        put_float(game, record + 0x3Cu, 50.0f);
        put_float(game, record + 0x44u, 1000.0f);
    }
    {
        const u32 record = 0x08CF21CCu;
        clear_record_463(game, record);
        put_float(game, record, 2.185801f);
        put_float(game, record + 0x04u, 0.775372f);
        put_float(game, record + 0x08u, -2.859308f);
        put_float(game, record + 0x0Cu, -0.640074f);
        put_float(game, record + 0x10u, 0.768437f);
        put_float(game, record + 0x14u, -0.943536f);
        put_float(game, record + 0x1Cu, 50.0f);
        put_float(game, record + 0x20u, 2.185801f);
        put_float(game, record + 0x24u, 0.775372f);
        put_float(game, record + 0x28u, -2.859308f);
        put_float(game, record + 0x2Cu, -0.640074f);
        put_float(game, record + 0x30u, 0.768437f);
        put_float(game, record + 0x34u, -0.943536f);
        put_float(game, record + 0x3Cu, 50.0f);
        put_float(game, record + 0x44u, 1000.0f);
    }
    {
        const u32 record = 0x08CF2214u;
        left = clear_record_463(game, record);
        put_float(game, record, 3.186325f);
        put_float(game, record + 0x04u, 0.908984f);
        put_float(game, record + 0x08u, -1.721046f);
        put_float(game, record + 0x0Cu, -0.188101f);
        put_float(game, record + 0x10u, 0.860442f);
        put_float(game, record + 0x14u, -1.204626f);
        put_float(game, record + 0x1Cu, 50.0f);
        put_float(game, record + 0x20u, 3.186325f);
        put_float(game, record + 0x24u, 0.908984f);
        put_float(game, record + 0x28u, -1.721046f);
        put_float(game, record + 0x2Cu, -0.188101f);
        put_float(game, record + 0x30u, 0.860442f);
        put_float(game, record + 0x34u, -1.204626f);
        put_float(game, record + 0x3Cu, 50.0f);
        put_float(game, record + 0x44u, 1000.0f);
    }
    return left;
}

} // namespace gt::game
