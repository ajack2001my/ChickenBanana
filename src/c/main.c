#include <pebble.h>

#define SECONDS_SHOWN 5

#if defined(PBL_COLOR)
#define ARM_FIRST -6
#define ARM_LAST 5
#define SEC_LINES 4
#else
#define ARM_FIRST -3
#define ARM_LAST 2
#define SEC_LINES 2
#endif

#if PBL_DISPLAY_HEIGHT >= 228
#define DATE_FONT FONT_KEY_GOTHIC_28_BOLD
#else
#define DATE_FONT FONT_KEY_GOTHIC_24_BOLD
#endif

#if defined(PBL_ROUND) && PBL_DISPLAY_WIDTH == 180
#define DATE_RECT GRect(26, 32, 40, 28)
#define DATE_ALIGN GTextAlignmentCenter
#elif defined(PBL_ROUND)
#define DATE_RECT GRect(47, 50, 40, 34)
#define DATE_ALIGN GTextAlignmentCenter
#elif PBL_DISPLAY_HEIGHT >= 228
#define DATE_RECT GRect(19, 19, 50, 34)
#define DATE_ALIGN GTextAlignmentLeft
#else
#define DATE_RECT GRect(15, 15, 40, 28)
#define DATE_ALIGN GTextAlignmentLeft
#endif

static Window *s_window;
static Layer *s_canvas;
static GBitmap *s_bg;
static struct tm s_tm;
static int s_secs_left;
static char s_date[4];

static GPoint point_on(GPoint c, int32_t angle, int32_t dist) {
  angle %= TRIG_MAX_ANGLE;
  return GPoint(c.x + (dist * sin_lookup(angle)) / TRIG_MAX_RATIO,
                c.y - (dist * cos_lookup(angle)) / TRIG_MAX_RATIO);
}

static GPoint offset_point(GPoint p, int32_t angle, int off) {
  angle %= TRIG_MAX_ANGLE;
  return GPoint(p.x + (cos_lookup(angle) * off) / TRIG_MAX_RATIO,
                p.y + (sin_lookup(angle) * off) / TRIG_MAX_RATIO);
}

static void draw_arm(GContext *ctx, GPoint c, int32_t angle, int32_t len) {
  angle %= TRIG_MAX_ANGLE;
  GPoint tip = point_on(c, angle, len);
  for (int off = ARM_FIRST; off <= ARM_LAST; off++) {
    GColor col = (off == ARM_FIRST || off == ARM_LAST) ? GColorBlack : GColorWhite;
    graphics_context_set_stroke_color(ctx, col);
    graphics_draw_line(ctx, offset_point(c, angle, off), offset_point(tip, angle, off));
  }
  int32_t s = sin_lookup(angle);
  int32_t co = cos_lookup(angle);
  graphics_context_set_stroke_color(ctx, GColorBlack);
  for (int step = 0; step < 2; step++) {
    GPoint base = GPoint(tip.x - (step * s) / TRIG_MAX_RATIO, tip.y + (step * co) / TRIG_MAX_RATIO);
    graphics_draw_line(ctx, offset_point(base, angle, ARM_FIRST), offset_point(base, angle, ARM_LAST));
  }
}

static GColor sec_color(int off) {
#if defined(PBL_COLOR)
  return GColorRed;
#else
  return off == 0 ? GColorBlack : GColorWhite;
#endif
}

static void draw_sec_seg(GContext *ctx, GPoint c, int32_t angle, int32_t len) {
  angle %= TRIG_MAX_ANGLE;
  GPoint tip = point_on(c, angle, len);
  for (int off = 0; off < SEC_LINES; off++) {
    graphics_context_set_stroke_color(ctx, sec_color(off));
    graphics_draw_line(ctx, offset_point(c, angle, off), offset_point(tip, angle, off));
  }
}

static void draw_seconds(GContext *ctx, GPoint c, int32_t angle, int32_t len, int32_t tail) {
  draw_sec_seg(ctx, c, angle + TRIG_MAX_ANGLE / 2, tail);
  draw_sec_seg(ctx, c, angle, len);
}

static void canvas_update(Layer *layer, GContext *ctx) {
  GRect b = layer_get_bounds(layer);
  GPoint c = GPoint((b.size.w - 1) / 2, (b.size.h - 1) / 2);
  int32_t minute_len = b.size.w / 2;
  int32_t hour_len = minute_len * 72 / 100;
  int32_t tail = b.size.w * 5 / 100;
  int32_t hour_angle = TRIG_MAX_ANGLE * ((s_tm.tm_hour % 12) * 60 + s_tm.tm_min) / (12 * 60);
  int32_t minute_angle = TRIG_MAX_ANGLE * s_tm.tm_min / 60;
  int32_t sec_angle = TRIG_MAX_ANGLE * s_tm.tm_sec / 60;

  graphics_draw_bitmap_in_rect(ctx, s_bg, b);

  snprintf(s_date, sizeof(s_date), "%d", s_tm.tm_mday);
  graphics_context_set_text_color(ctx, GColorBlack);
  graphics_draw_text(ctx, s_date, fonts_get_system_font(DATE_FONT), DATE_RECT,
                     GTextOverflowModeFill, DATE_ALIGN, NULL);

  draw_arm(ctx, c, hour_angle + TRIG_MAX_ANGLE / 2, tail);
  draw_arm(ctx, c, hour_angle, hour_len);
  draw_arm(ctx, c, minute_angle + TRIG_MAX_ANGLE / 2, tail);
  draw_arm(ctx, c, minute_angle, minute_len);

  if (s_secs_left > 0) {
    draw_seconds(ctx, c, sec_angle, minute_len, tail);
  }
}

static void tick_handler(struct tm *tick_time, TimeUnits units_changed) {
  s_tm = *tick_time;
  if (s_secs_left > 0) {
    s_secs_left--;
    if (s_secs_left == 0) {
      tick_timer_service_subscribe(MINUTE_UNIT, tick_handler);
    }
  }
  layer_mark_dirty(s_canvas);
}

static void tap_handler(AccelAxisType axis, int32_t direction) {
  time_t now = time(NULL);
  s_tm = *localtime(&now);
  if (s_secs_left == 0) {
    tick_timer_service_subscribe(SECOND_UNIT, tick_handler);
  }
  s_secs_left = SECONDS_SHOWN;
  layer_mark_dirty(s_canvas);
}

static void window_load(Window *window) {
  Layer *root = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(root);
  s_canvas = layer_create(bounds);
  layer_set_update_proc(s_canvas, canvas_update);
  layer_add_child(root, s_canvas);
  s_bg = gbitmap_create_with_resource(RESOURCE_ID_BG);
}

static void window_unload(Window *window) {
  layer_destroy(s_canvas);
  gbitmap_destroy(s_bg);
}

static void init(void) {
  s_window = window_create();
  window_set_window_handlers(s_window, (WindowHandlers) {
    .load = window_load,
    .unload = window_unload,
  });
  window_stack_push(s_window, true);

  time_t now = time(NULL);
  s_tm = *localtime(&now);
  tick_timer_service_subscribe(MINUTE_UNIT, tick_handler);
  accel_tap_service_subscribe(tap_handler);
}

static void deinit(void) {
  accel_tap_service_unsubscribe();
  tick_timer_service_unsubscribe();
  window_destroy(s_window);
}

int main(void) {
  init();
  app_event_loop();
  deinit();
}
