// Functions that share the helpers of this file.
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/types/0891.hpp"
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
GT_FUNCTION(0x0891CA34u, initialize_default_records, Word, (Game &game, u32 category, u32 id)) {
    GT_FRAME(0x60u);
    u32 left = 0u;
    if (category != 1u) {
        return 1u;
    }
    if (id != 0xFFFFu) {
        return 0xFFFFu;
    }

    {
        const Ptr<Object_0891CA34_record> record = &g_vehicle_relative_transform_table;
        record->f0 = 0u;
        record->f4 = 2.0f;
        record->f8 = 5.0f;
        record->fC = 0u;
        record->f10 = 210.0f;
        record->f14 = 0u;
        record->f18 = 50.0f;
        record->f1C = 0u;
        record->f20 = 0.5f;
        record->f24 = 5.0f;
        record->f28 = 0u;
        record->f2C = 210.0f;
        record->f30 = 0u;
        record->f34 = 50.0f;
        record->f38 = 0u;
        record->f3C = 0.5f;
        record->f40 = 5.0f;
        record->f44 = 0u;
        record->f48 = -30.0f;
        record->f4C = 0u;
        record->f50 = 50.0f;
        record->f54 = 0u;
        record->f58 = 0.5f;
        record->f5C = 5.0f;
        record->f60 = 0u;
        record->f64 = 150.0f;
        record->f68 = 0u;
        record->f6C = 50.0f;
        record->f70 = 0u;
        record->f74 = 0.5f;
        record->f78 = 5.0f;
        record->f7C = 0u;
        record->f80 = 30.0f;
        record->f84 = 0u;
        record->f88 = 50.0f;
    }
    {
        const Ptr<Object_0891CA34_record_v2> record = &g_four_phase_table_default;
        clear_record_463(game, record);
        record->f0 = 0u;
        record->f4 = 1.489964f;
        record->f8 = -4.660351f;
        record->fC = 0u;
        record->f10 = 0.040741f;
        record->f14 = -0.184883f;
        record->f1C = 32.88019f;
        record->f20 = 0u;
        record->f24 = 0.777221f;
        record->f28 = -4.626381f;
        record->f2C = 0u;
        record->f30 = 0.542418f;
        record->f34 = -0.015123f;
        record->f3C = 35.96875f;
        record->f44 = 1000.0f;
    }
    {
        const Ptr<Object_0891CA34_record_v13> record = &g_default_record_v13;
        clear_record_463(game, record);
        record->f0 = 1.783421f;
        record->f4 = 0.840538f;
        record->f8 = 4.682507f;
        record->fC = 0u;
        record->f10 = 0.6f;
        record->f14 = 0u;
        record->f18 = -12.752778f;
        record->f1C = 35.552105f;
        record->f20 = 2.298291f;
        record->f24 = 1.151262f;
        record->f28 = 4.317035f;
        record->f2C = -0.119719f;
        record->f30 = 0.512099f;
        record->f34 = 0.081613f;
        record->f38 = -8.44663f;
        record->f3C = 35.57034f;
        record->f40 = 2u;
        record->f44 = 1000.0f;
    }
    {
        const Ptr<Object_0891CA34_record_v18> record = &g_default_record_v18;
        clear_record_463(game, record);
        record->f0 = -1.648354f;
        record->f4 = 1.083921f;
        record->f8 = -3.17312f;
        record->fC = 0.211868f;
        record->f10 = 0.065438f;
        record->f14 = -0.330133f;
        record->f18 = 0.040286f;
        record->f1C = 60.268234f;
        record->f20 = -1.225788f;
        record->f24 = 0.781785f;
        record->f28 = -3.38608f;
        record->f2C = 0.339754f;
        record->f30 = 0.11955f;
        record->f34 = -0.27307f;
        record->f38 = 0.040286f;
        record->f3C = 60.268234f;
        record->f40 = 2u;
        record->f44 = 1000.0f;
    }
    {
        const Ptr<Object_0891CA34_record_v19> record = &g_four_phase_table_one;
        clear_record_463(game, record);
        record->f0 = -2.638137f;
        record->f4 = 1.330914f;
        record->f8 = -4.376019f;
        record->fC = 0.207957f;
        record->f10 = 0.2353f;
        record->f14 = -0.239689f;
        record->f1C = 37.903637f;
        record->f20 = -1.245474f;
        record->f24 = 0.929798f;
        record->f28 = -4.747168f;
        record->f2C = 0.10999f;
        record->f30 = 0.274029f;
        record->f34 = -0.077706f;
        record->f38 = -1.750207f;
        record->f3C = 37.903637f;
        record->f44 = 1000.0f;
    }
    {
        const Ptr<Object_0891CA34_record_v20> record = &g_default_record_v20;
        clear_record_463(game, record);
        record->f0 = 3.403111f;
        record->f4 = 3.602166f;
        record->f8 = -1.583388f;
        record->fC = 0.030444f;
        record->f10 = 0.474497f;
        record->f14 = -0.211239f;
        record->f18 = 1.432392f;
        record->f1C = 39.333252f;
        record->f20 = 4.112437f;
        record->f24 = 2.66542f;
        record->f28 = -1.386789f;
        record->f2C = 0.031189f;
        record->f30 = 0.441561f;
        record->f34 = -0.187682f;
        record->f38 = -2.86479f;
        record->f3C = 37.16657f;
        record->f40 = 2u;
        record->f44 = 1000.0f;
    }
    {
        const Ptr<Object_0891CA34_record_v21> record = &g_default_record_v21;
        clear_record_463(game, record);
        record->f0 = -2.436975f;
        record->f4 = 0.786311f;
        record->f8 = 4.355781f;
        record->fC = 0.2643f;
        record->f10 = 0.475088f;
        record->f14 = 0.180295f;
        record->f1C = 31.757797f;
        record->f20 = -1.440358f;
        record->f24 = 1.176606f;
        record->f28 = 5.135673f;
        record->f2C = 0.296866f;
        record->f30 = 0.47592f;
        record->f34 = 0.12016f;
        record->f3C = 31.757797f;
        record->f40 = 2u;
        record->f44 = 1000.0f;
    }
    {
        const Ptr<Object_0891CA34_record_v22> record = &g_four_phase_table_two;
        clear_record_463(game, record);
        record->f0 = -2.363279f;
        record->f4 = 0.410214f;
        record->f8 = -2.558431f;
        record->fC = 0.2446f;
        record->f10 = 0.656491f;
        record->f14 = -0.286949f;
        record->f18 = -2.7305f;
        record->f1C = 45.94789f;
        record->f20 = -2.219689f;
        record->f24 = 1.16434f;
        record->f28 = -3.213336f;
        record->f2C = 0.265967f;
        record->f30 = 0.278258f;
        record->f34 = -0.327922f;
        record->f38 = -3.661557f;
        record->f3C = 45.94789f;
        record->f44 = 1000.0f;
    }
    {
        const Ptr<Object_0891CA34_record_v23> record = &g_default_record_v23;
        clear_record_463(game, record);
        record->f0 = 2.607667f;
        record->f4 = 1.363558f;
        record->f8 = 3.675327f;
        record->fC = -0.281949f;
        record->f10 = 0.434543f;
        record->f14 = 0.285706f;
        record->f18 = -6.016057f;
        record->f1C = 41.99994f;
        record->f20 = 3.151751f;
        record->f24 = 1.112176f;
        record->f28 = 3.264341f;
        record->f2C = -0.251782f;
        record->f30 = 0.578075f;
        record->f34 = 0.292275f;
        record->f38 = -7.161973f;
        record->f3C = 39.999924f;
        record->f40 = 2u;
        record->f44 = 1000.0f;
    }
    {
        const Ptr<Object_0891CA34_record_v24> record = &g_default_record_v24;
        clear_record_463(game, record);
        record->f0 = -0.847517f;
        record->f4 = 1.153394f;
        record->f8 = -4.268503f;
        record->fC = -0.102927f;
        record->f10 = 0.238352f;
        record->f14 = -0.060427f;
        record->f18 = -11.642683f;
        record->f1C = 52.148445f;
        record->f20 = -1.146966f;
        record->f24 = 1.18757f;
        record->f28 = -3.717016f;
        record->f2C = -0.103541f;
        record->f30 = 0.161336f;
        record->f34 = -0.094444f;
        record->f38 = -11.642683f;
        record->f3C = 47.21097f;
        record->f40 = 2u;
        record->f44 = 1000.0f;
    }
    {
        const Ptr<Object_0891CA34_record_v3> record = &g_four_phase_table_three;
        clear_record_463(game, record);
        record->f0 = -1.265409f;
        record->f4 = 1.5353f;
        record->f8 = -3.341447f;
        record->fC = 0.378133f;
        record->f10 = 0.405611f;
        record->f14 = -0.274213f;
        record->f1C = 56.359406f;
        record->f20 = -1.411863f;
        record->f24 = 0.595205f;
        record->f28 = -3.60586f;
        record->f2C = 0.407602f;
        record->f30 = 0.569375f;
        record->f34 = -0.219216f;
        record->f3C = 56.359406f;
        record->f44 = 1000.0f;
    }
    {
        const Ptr<Object_0891CA34_record_v4> record = &g_default_record_v4;
        clear_record_463(game, record);
        record->f0 = -2.321081f;
        record->f4 = 2.919583f;
        record->f8 = 2.05786f;
        record->fC = 0.005448f;
        record->f10 = 0.367868f;
        record->f14 = 0.355366f;
        record->f1C = 47.66665f;
        record->f20 = -1.829068f;
        record->f24 = 3.562193f;
        record->f28 = 1.697818f;
        record->f2C = -0.032869f;
        record->f30 = 0.420782f;
        record->f34 = 0.383406f;
        record->f3C = 47.66665f;
        record->f40 = 2u;
        record->f44 = 1000.0f;
    }
    {
        const Ptr<Object_0891CA34_record_v5> record = &g_default_record_v5;
        clear_record_463(game, record);
        record->f0 = 1.16828f;
        record->f4 = 0.80881f;
        record->f8 = -4.244623f;
        record->fC = -0.656176f;
        record->f10 = 0.592197f;
        record->f14 = -0.304249f;
        record->f1C = 50.0f;
        record->f20 = 0.909938f;
        record->f24 = 0.778138f;
        record->f28 = -3.686668f;
        record->f2C = -0.656176f;
        record->f30 = 0.592197f;
        record->f34 = -0.304249f;
        record->f3C = 50.0f;
        record->f40 = 2u;
        record->f44 = 1000.0f;
    }
    {
        const Ptr<Object_0891CA34_record_v6> record = &g_three_phase_table_other;
        clear_record_463(game, record);
        record->f0 = -1.891676f;
        record->f4 = 0.951335f;
        record->f8 = -3.158058f;
        record->fC = 0.076192f;
        record->f10 = 0.263175f;
        record->f14 = -0.125892f;
        record->f18 = -9.968574f;
        record->f1C = 49.99225f;
        record->f20 = -1.424987f;
        record->f24 = 0.685509f;
        record->f28 = -3.808051f;
        record->f2C = 0.081894f;
        record->f30 = 0.480496f;
        record->f34 = -0.039244f;
        record->f38 = -8.862946f;
        record->f3C = 45.708393f;
        record->f44 = 1000.0f;
    }
    {
        const Ptr<Object_0891CA34_record_v7> record = &g_default_record_v7;
        clear_record_463(game, record);
        record->f0 = -0.877807f;
        record->f4 = 1.400211f;
        record->f8 = 4.657006f;
        record->fC = 0.657273f;
        record->f10 = 0.548255f;
        record->f14 = 0.238317f;
        record->f18 = -5.362527f;
        record->f1C = 49.83857f;
        record->f20 = 2.298291f;
        record->f24 = 1.151262f;
        record->f28 = 4.317035f;
        record->f2C = -0.119719f;
        record->f30 = 0.512099f;
        record->f34 = 0.081613f;
        record->f38 = -8.44663f;
        record->f3C = 35.57034f;
        record->f44 = 1000.0f;
    }
    {
        const Ptr<Object_0891CA34_record_v8> record = &g_default_record_v8;
        clear_record_463(game, record);
        record->f0 = -2.258685f;
        record->f4 = 0.537613f;
        record->f8 = 2.852137f;
        record->fC = 0.015522f;
        record->f10 = 0.547278f;
        record->f14 = 0.012251f;
        record->f18 = 0.264097f;
        record->f1C = 56.927082f;
        record->f20 = -2.258685f;
        record->f24 = 0.537613f;
        record->f28 = 2.852137f;
        record->f2C = 0.015522f;
        record->f30 = 0.547278f;
        record->f34 = 0.012251f;
        record->f38 = 0.264097f;
        record->f3C = 56.927082f;
        record->f44 = 1000.0f;
    }
    {
        const Ptr<Object_0891CA34_record_v9> record = &g_three_phase_table_one;
        clear_record_463(game, record);
        record->f0 = -0.737239f;
        record->f4 = 1.020817f;
        record->f8 = -4.596376f;
        record->fC = 0.415346f;
        record->f10 = 0.413697f;
        record->f14 = -0.132584f;
        record->f18 = -4.297183f;
        record->f1C = 50.0f;
        record->f20 = -0.588517f;
        record->f24 = 0.942478f;
        record->f28 = -4.020401f;
        record->f2C = 0.415346f;
        record->f30 = 0.413697f;
        record->f34 = -0.132584f;
        record->f38 = -4.297183f;
        record->f3C = 50.0f;
        record->f44 = 1000.0f;
    }
    {
        const Ptr<Object_0891CA34_record_v10> record = &g_default_record_v10;
        clear_record_463(game, record);
        record->f0 = -0.933248f;
        record->f4 = 1.280303f;
        record->f8 = -3.62117f;
        record->fC = 0.330516f;
        record->f10 = 0.153646f;
        record->f14 = -0.275125f;
        record->f18 = -0.286478f;
        record->f1C = 50.0f;
        record->f20 = 0.443006f;
        record->f24 = 1.100569f;
        record->f28 = -3.870442f;
        record->f2C = -0.225113f;
        record->f30 = 0.213831f;
        record->f34 = -0.131822f;
        record->f38 = -7.73493f;
        record->f3C = 50.0f;
        record->f44 = 1000.0f;
    }
    {
        const Ptr<Object_0891CA34_record_v11> record = &g_default_record_v11;
        clear_record_463(game, record);
        record->f0 = 0.22645f;
        record->f4 = 1.910654f;
        record->f8 = 3.880853f;
        record->fC = -0.135533f;
        record->f10 = 0.565729f;
        record->f14 = 0.024675f;
        record->f18 = -8.880845f;
        record->f1C = 50.0f;
        record->f20 = 0.22645f;
        record->f24 = 1.910654f;
        record->f28 = 3.880853f;
        record->f2C = -0.135533f;
        record->f30 = 0.565729f;
        record->f34 = 0.024675f;
        record->f38 = -8.880845f;
        record->f3C = 50.0f;
        record->f44 = 1000.0f;
    }
    {
        const Ptr<Object_0891CA34_record_v12> record = &g_timed_row_pose_table;
        // The one record cleared through the pointer at 0x08CB6068; its fields are set at the fixed address.
        clear_record_463(game, g_08CB6068);
        record->f0 = -2.064677f;
        record->f4 = 1.551642f;
        record->f8 = -4.316094f;
        record->fC = 0.167407f;
        record->f10 = 0.24985f;
        record->f14 = -0.201601f;
        record->f1C = 40.94532f;
        record->f20 = -2.823222f;
        record->f24 = 0.971047f;
        record->f28 = 4.131653f;
        record->f2C = 0.013452f;
        record->f30 = 0.719548f;
        record->f34 = 0.001959f;
        record->f38 = -5.223763f;
        record->f3C = 45.427135f;
        record->f44 = 1000.0f;
    }
    {
        const Ptr<Object_0891CA34_record_v14> record = &g_vehicle_pose_table;
        clear_record_463(game, record);
        record->f0 = -2.232266f;
        record->f4 = 0.706658f;
        record->f8 = -3.432609f;
        record->fC = 0.621862f;
        record->f10 = 0.420702f;
        record->f14 = -0.658214f;
        record->f18 = -10.237144f;
        record->f1C = 40.9349f;
        record->f20 = -2.232266f;
        record->f24 = 0.706658f;
        record->f28 = -3.432609f;
        record->f2C = 0.621862f;
        record->f30 = 0.420702f;
        record->f34 = -0.658214f;
        record->f38 = -10.237144f;
        record->f3C = 40.9349f;
        record->f44 = 1000.0f;
    }
    {
        const Ptr<Object_0891CA34_record_v15> record = &g_default_record_v15;
        clear_record_463(game, record);
        record->f0 = -0.566145f;
        record->f4 = 0.760342f;
        record->f8 = -4.130772f;
        record->fC = 0.531177f;
        record->f10 = 0.601405f;
        record->f14 = -0.146227f;
        record->f1C = 50.0f;
        record->f20 = -0.703702f;
        record->f24 = 0.661056f;
        record->f28 = -3.079063f;
        record->f2C = 0.636517f;
        record->f30 = 0.601405f;
        record->f34 = -0.307797f;
        record->f3C = 50.0f;
        record->f44 = 1000.0f;
    }
    {
        const Ptr<Object_0891CA34_record_v16> record = &g_default_record_v16;
        clear_record_463(game, record);
        record->f0 = 2.185801f;
        record->f4 = 0.775372f;
        record->f8 = -2.859308f;
        record->fC = -0.640074f;
        record->f10 = 0.768437f;
        record->f14 = -0.943536f;
        record->f1C = 50.0f;
        record->f20 = 2.185801f;
        record->f24 = 0.775372f;
        record->f28 = -2.859308f;
        record->f2C = -0.640074f;
        record->f30 = 0.768437f;
        record->f34 = -0.943536f;
        record->f3C = 50.0f;
        record->f44 = 1000.0f;
    }
    {
        const Ptr<Object_0891CA34_record_v17> record = &g_default_record_v17;
        left = clear_record_463(game, record);
        record->f0 = 3.186325f;
        record->f4 = 0.908984f;
        record->f8 = -1.721046f;
        record->fC = -0.188101f;
        record->f10 = 0.860442f;
        record->f14 = -1.204626f;
        record->f1C = 50.0f;
        record->f20 = 3.186325f;
        record->f24 = 0.908984f;
        record->f28 = -1.721046f;
        record->f2C = -0.188101f;
        record->f30 = 0.860442f;
        record->f34 = -1.204626f;
        record->f3C = 50.0f;
        record->f44 = 1000.0f;
    }
    return left;
}

} // namespace gt::game
