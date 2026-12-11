#include <pebble.h>

#include "words.h"

#define SIDE_MARGIN 4
#define PERSIST_KEY_LANGUAGE 1  // set only when chosen in settings; unset follows the watch

typedef enum {
  LANGUAGE_RU = 0,
  LANGUAGE_EN = 1,
} Language;

typedef struct {
  uint32_t resource;
  int16_t px;
} FontSpec;

// Largest first: the word gets the biggest font it fits in.
static const FontSpec FONT_SPECS[] = {
#if defined(PBL_PLATFORM_EMERY) || defined(PBL_PLATFORM_GABBRO)
  {RESOURCE_ID_FONT_WORD_60, 60},
  {RESOURCE_ID_FONT_WORD_52, 52},
#endif
  {RESOURCE_ID_FONT_WORD_46, 46},
  {RESOURCE_ID_FONT_WORD_40, 40},
  {RESOURCE_ID_FONT_WORD_34, 34},
};
#define FONT_COUNT ARRAY_LENGTH(FONT_SPECS)

// PT Sans Narrow's capitals are 0.7 em tall.
#define CAP_HEIGHT(px) ((px) * 7 / 10)

static Window *s_window;
static Layer *s_canvas;
static GFont s_fonts[FONT_COUNT];

static const WordList *s_list;
static uint16_t *s_order;  // shuffled indices into s_list, walked like a deck of cards
static uint16_t s_next;    // next position in s_order
static const char *s_word;

static Language current_language(void) {
  if (persist_exists(PERSIST_KEY_LANGUAGE)) {
    return persist_read_int(PERSIST_KEY_LANGUAGE);
  }
  return strncmp(i18n_get_system_locale(), "ru", 2) == 0 ? LANGUAGE_RU : LANGUAGE_EN;
}

static const WordList *current_list(void) {
  return current_language() == LANGUAGE_EN ? &WORDS_EN : &WORDS_RU;
}

static void use_list(const WordList *list) {
  s_list = list;
  for (uint16_t i = 0; i < list->count; i++) {
    s_order[i] = i;
  }
  s_next = list->count;  // forces a shuffle on the next word
}

static void shuffle_order(void) {
  for (int i = s_list->count - 1; i > 0; i--) {
    int j = rand() % (i + 1);
    uint16_t tmp = s_order[i];
    s_order[i] = s_order[j];
    s_order[j] = tmp;
  }
  s_next = 0;
}

static void next_word(void) {
  if (s_next >= s_list->count) {
    shuffle_order();
    // A fresh deck must not start with the word that ended the last one.
    uint16_t last = s_list->count - 1;
    if (s_list->words[s_order[0]] == s_word) {
      uint16_t tmp = s_order[0];
      s_order[0] = s_order[last];
      s_order[last] = tmp;
    }
  }
  s_word = s_list->words[s_order[s_next++]];
  layer_mark_dirty(s_canvas);
}

static void canvas_update(Layer *layer, GContext *ctx) {
  GRect bounds = layer_get_bounds(layer);

  size_t i = 0;
  for (; i < FONT_COUNT - 1; i++) {
    GSize size = graphics_text_layout_get_content_size(s_word, s_fonts[i], GRect(0, 0, 1000, 200),
                                                       GTextOverflowModeFill, GTextAlignmentLeft);
    if (size.w <= bounds.size.w - 2 * SIDE_MARGIN) {
      break;
    }
  }
  int16_t px = FONT_SPECS[i].px;

  // Pebble puts the baseline px below the top of the text box. Words are all
  // capitals, so centre the capitals rather than the whole line, whose top
  // part is room for accents. The box extends below the baseline for Д and Ц.
  int16_t baseline = (bounds.size.h + CAP_HEIGHT(px)) / 2;
  graphics_context_set_text_color(ctx, GColorWhite);
  graphics_draw_text(ctx, s_word, s_fonts[i],
                     GRect(0, baseline - px, bounds.size.w, px + px / 2),
                     GTextOverflowModeFill, GTextAlignmentCenter, NULL);
}

// Settings from the phone's config page (src/pkjs/config.json).
static void inbox_received(DictionaryIterator *iter, void *context) {
  Tuple *tuple = dict_find(iter, MESSAGE_KEY_LANGUAGE);
  if (!tuple || tuple->type != TUPLE_CSTRING) {
    return;
  }
  const char *value = tuple->value->cstring;
  if (strcmp(value, "ru") == 0) {
    persist_write_int(PERSIST_KEY_LANGUAGE, LANGUAGE_RU);
  } else if (strcmp(value, "en") == 0) {
    persist_write_int(PERSIST_KEY_LANGUAGE, LANGUAGE_EN);
  } else {
    persist_delete(PERSIST_KEY_LANGUAGE);  // "auto"
  }
  if (current_list() != s_list) {
    use_list(current_list());
    next_word();
  }
}

static void next_click(ClickRecognizerRef recognizer, void *context) {
  next_word();
}

static void click_config(void *context) {
  window_single_click_subscribe(BUTTON_ID_SELECT, next_click);
  window_single_click_subscribe(BUTTON_ID_DOWN, next_click);
}

static void window_load(Window *window) {
  Layer *root = window_get_root_layer(window);
  s_canvas = layer_create(layer_get_bounds(root));
  layer_set_update_proc(s_canvas, canvas_update);
  layer_add_child(root, s_canvas);
  next_word();
}

static void window_unload(Window *window) {
  layer_destroy(s_canvas);
}

static void init(void) {
  time_t now;
  uint16_t ms;
  time_ms(&now, &ms);
  srand((unsigned)now * 1000u + ms);

  for (size_t i = 0; i < FONT_COUNT; i++) {
    s_fonts[i] = fonts_load_custom_font(resource_get_handle(FONT_SPECS[i].resource));
  }

  uint16_t capacity = WORDS_RU.count > WORDS_EN.count ? WORDS_RU.count : WORDS_EN.count;
  s_order = malloc(capacity * sizeof(s_order[0]));
  use_list(current_list());

  app_message_register_inbox_received(inbox_received);
  app_message_open(128, 64);

  s_window = window_create();
  window_set_background_color(s_window, GColorBlack);
  window_set_click_config_provider(s_window, click_config);
  window_set_window_handlers(s_window, (WindowHandlers){
                                           .load = window_load,
                                           .unload = window_unload,
                                       });
  window_stack_push(s_window, false);
}

static void deinit(void) {
  window_destroy(s_window);
  free(s_order);
  for (size_t i = 0; i < FONT_COUNT; i++) {
    fonts_unload_custom_font(s_fonts[i]);
  }
}

int main(void) {
  init();
  app_event_loop();
  deinit();
}
