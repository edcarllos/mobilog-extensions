/* Onde chove — quanto chove agora, onde chove mais e quanto chove num ponto escolhido.
 *
 * Trabalha com o clima, não com o trânsito ("modules": ["clima"] no manifesto): o app a liga quando o
 * cenário simula o clima, e ela funciona também sem os veículos. Os campos mudam a cada minuto simulado, e
 * quando o cenário é editado: a extensão olha a versão do da chuva (barato) e só o lê inteiro quando é outra.
 */
#define MLX_DEFINE_ALLOCATOR
#include "mobilog_ext.h"

#define HISTORY 240  /* minutos no gráfico */
#define WET 0.1f     /* mm/h a partir do qual conta como chuva */
#define BLUE 0xFFE88A2Au /* 0xAABBGGRR */
#define DARK 0xFFB04A1Au

static uint64_t version_; /* do campo lido (0: nenhum) */
static double time_;
static float most_, mean_, wetShare_, wind_;
static double mostLon_, mostLat_;
static float histX_[HISTORY], histMost_[HISTORY], histMean_[HISTORY];
static uint32_t histCount_;

/* O ponto escolhido no mapa. */
static int probing_, probed_;
static double probeLon_, probeLat_;
static float probeRain_;

static double clock_;
static uint8_t req_[4096], ui_[1 << 14], scratch_[(1 << 14) + 128];

/* O campo inteiro: o máximo, onde ele está, a média e quanto da área está molhada. */
static void readRain(void) {
    mlx_field f;
    if (mlx_field_read("chuva", &f) != 0) return;
    if (f.time < time_) histCount_ = 0; /* a simulação recomeçou */
    else if (histCount_ && f.time == time_) --histCount_; /* editado: o mesmo minuto, com outros valores */
    time_ = f.time;
    uint32_t top = 0, wet = 0;
    double sum = 0;
    const uint32_t cells = f.cols * f.rows;
    for (uint32_t i = 0; i < cells; ++i) {
        sum += f.values[i];
        wet += f.values[i] >= WET;
        if (f.values[i] > f.values[top]) top = i;
    }
    most_ = f.values[top];
    mean_ = (float)(sum / cells);
    wetShare_ = (float)wet / (float)cells;
    mostLon_ = mlx_field_lon(&f, top % f.cols);
    mostLat_ = mlx_field_lat(&f, top / f.cols);
    if (probed_) probeRain_ = mlx_field_at(&f, probeLon_, probeLat_);

    if (histCount_ == HISTORY) {
        for (uint32_t i = 1; i < HISTORY; ++i)
            histX_[i - 1] = histX_[i], histMost_[i - 1] = histMost_[i], histMean_[i - 1] = histMean_[i];
        --histCount_;
    }
    histX_[histCount_] = (float)(time_ / 60);
    histMost_[histCount_] = most_;
    histMean_[histCount_++] = mean_;
}

/* O vento é o mesmo na área toda: basta o meio dela. */
static void readWind(void) {
    static const char* const parts[] = {"vento_u", "vento_v"}; /* para leste, para norte */
    double squares = 0;
    for (int i = 0; i < 2; ++i) {
        mlx_field f;
        if (mlx_field_read(parts[i], &f) != 0) return;
        const double v = mlx_field_at(&f, (mlx_field_lon(&f, 0) + mlx_field_lon(&f, f.cols - 1)) / 2,
                                      (mlx_field_lat(&f, 0) + mlx_field_lat(&f, f.rows - 1)) / 2);
        squares += v * v;
    }
    wind_ = (float)(__builtin_sqrt(squares) * 3.6);
}

static const char* rainText(char* out, size_t cap, float mmh) {
    char num[24];
    mlx_fmt_num(num, mmh, mmh < 10 ? 1 : 0);
    return mlx_cat(out, cap, num, " mm/h", (const char*)0);
}

static void marker(mlx_writer* w, double lon, double lat, uint32_t color, float mmh) {
    char text[32];
    mlx_w_point(w, lon, lat);
    mlx_w_str(w, "dot");
    mlx_w_u32(w, color);
    mlx_w_str(w, rainText(text, sizeof text, mmh));
}

static void draw(void) {
    const int peak = version_ && most_ >= WET, point = version_ && probed_;
    mlx_writer w;
    mlx_w_init(&w, req_, sizeof req_);
    mlx_w_str(&w, "chuva");
    mlx_w_u32(&w, 0); /* linhas */
    mlx_w_u32(&w, (uint32_t)(peak + point));
    if (peak) marker(&w, mostLon_, mostLat_, DARK, most_);
    if (point) marker(&w, probeLon_, probeLat_, BLUE, probeRain_);
    mlx_w_u32(&w, 0); /* áreas */
    mlx_w_u32(&w, 0); /* cores por trecho */
    mlx_call(MLX_FN_DRAW_SET_LAYER, &w, 0, 0);
}

static void chart(mlx_writer* w) {
    /* duas séries: mlx_ui_line_chart só tem uma */
    mlx_w_u8(w, MLX_UI_LINE_CHART);
    mlx_w_u32(w, 1);
    mlx_w_str(w, "Chuva (mm/h) por minuto simulado");
    mlx_w_u32(w, 2);
    mlx_w_str(w, "onde chove mais");
    mlx_w_u32(w, DARK);
    mlx_w_u32(w, histCount_);
    mlx_w_raw(w, histX_, histCount_ * 4);
    mlx_w_raw(w, histMost_, histCount_ * 4);
    mlx_w_str(w, "média da área");
    mlx_w_u32(w, BLUE);
    mlx_w_u32(w, histCount_);
    mlx_w_raw(w, histX_, histCount_ * 4);
    mlx_w_raw(w, histMean_, histCount_ * 4);
}

static void panel(void) {
    mlx_writer w;
    char text[96], num[24];
    mlx_w_init(&w, ui_, sizeof ui_);
    mlx_ui_begin(&w);
    if (!version_) {
        mlx_ui_text(&w, 1, "Esperando a primeira medida da chuva. Se demorar, confira a permissão \"Ler os campos da simulação\".");
    } else {
        mlx_ui_kpi(&w, "Onde chove mais", rainText(text, sizeof text, most_), most_ >= 50 ? 2 : 0);
        mlx_ui_kpi(&w, "Média da área", rainText(text, sizeof text, mean_), 0);
        mlx_fmt_num(num, wetShare_ * 100.0, 0);
        mlx_ui_kpi(&w, "Área com chuva", mlx_cat(text, sizeof text, num, "%", (const char*)0), 0);
        mlx_fmt_num(num, wind_, 0);
        mlx_ui_kpi(&w, "Vento", mlx_cat(text, sizeof text, num, " km/h", (const char*)0), 0);
        mlx_ui_button(&w, 1, "Ir até onde chove mais", 0, most_ < WET);

        mlx_ui_section(&w, 10, "Num ponto", "", 1);
        mlx_ui_button(&w, 2, probing_ ? "Toque no mapa..." : probed_ ? "Escolher outro ponto" : "Escolher no mapa", !probing_, 0);
        if (probed_) mlx_ui_text(&w, 0, mlx_cat(text, sizeof text, "Chove ", rainText(num, sizeof num, probeRain_), " ali agora.", (const char*)0));
        else mlx_ui_text(&w, 1, "Mostra quanto chove no lugar que você tocar, e acompanha.");
        mlx_ui_end_section(&w);

        mlx_ui_section(&w, 11, "Ao longo do tempo", "", 1);
        chart(&w);
        mlx_ui_end_section(&w);
    }
    mlx_ui_send(MLX_FN_UI_PANEL, "chuva", &w, scratch_, sizeof scratch_);
}

static void setProbing(int on) {
    mlx_writer w;
    mlx_w_init(&w, req_, sizeof req_);
    mlx_w_str(&w, "ponto");
    mlx_w_u8(&w, (uint8_t)on);
    if (mlx_call(MLX_FN_UI_TOOL, &w, 0, 0) == 0) probing_ = on;
}

static void update(void) {
    const uint64_t now = mlx_field_version("chuva");
    if (now == version_) return;
    version_ = now;
    if (now) {
        readRain();
        readWind();
    }
    draw();
}

MLX_EXPORT("mlx_api_version") int32_t api_version(void) { return MLX_API_VERSION; }

MLX_EXPORT("mlx_init") int32_t init(void) {
    const uint32_t mask = 1u << MLX_EV_FRAME;
    mobilog_call(MLX_FN_SUBSCRIBE, &mask, 4, 0, 0);
    return 0;
}

MLX_EXPORT("mlx_event") int32_t event(int32_t kind, const void* data, int32_t size) {
    mlx_reader r;
    mlx_r_init(&r, data, (size_t)size);
    uint32_t len;
    switch (kind) {
    case MLX_EV_FRAME:
        clock_ += mlx_r_f64(&r);
        if (clock_ < 0.25) return 0; /* quatro vezes por segundo bastam */
        clock_ = 0;
        update();
        return 0;
    case MLX_EV_PANEL: panel(); return 0;
    case MLX_EV_CHART: {
        mlx_writer w;
        mlx_w_init(&w, ui_, sizeof ui_);
        mlx_ui_begin(&w);
        chart(&w);
        mlx_ui_send(MLX_FN_UI_CHART, "chuva", &w, scratch_, sizeof scratch_);
        return 0;
    }
    case MLX_EV_TOOL: {
        mlx_r_str(&r, &len);
        const uint8_t action = mlx_r_u8(&r);
        const double lon = mlx_r_f64(&r), lat = mlx_r_f64(&r);
        if (action == MLX_TOOL_OFF) probing_ = 0;
        if (action != MLX_TOOL_TAP) return 0;
        probeLon_ = lon;
        probeLat_ = lat;
        probed_ = 1;
        mlx_field f;
        probeRain_ = mlx_field_read("chuva", &f) == 0 ? mlx_field_at(&f, lon, lat) : 0;
        draw();
        setProbing(0);
        return 1;
    }
    case MLX_EV_UI:
        mlx_r_str(&r, &len);
        for (uint32_t i = 0, count = mlx_r_u32(&r); i < count && !r.failed; ++i) {
            const uint32_t id = mlx_r_u32(&r);
            mlx_r_u8(&r);
            mlx_r_f64(&r);
            mlx_r_str(&r, &len);
            if (id == 1) {
                mlx_writer w;
                mlx_w_init(&w, req_, sizeof req_);
                mlx_w_point(&w, mostLon_, mostLat_);
                mlx_w_f32(&w, 14);
                mlx_call(MLX_FN_UI_FOCUS, &w, 0, 0);
            } else if (id == 2) setProbing(!probing_);
        }
        return 0;
    default: return 0;
    }
}
