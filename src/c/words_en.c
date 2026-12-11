#include "words.h"

// Neutral concrete nouns for the cognitive shuffle. Rules, enforced by
// tools/check_words.py: 5–6 letters from A–Z, no letter twice, and no X or Q
// (hard to start a word with).
static const char *const WORDS[] = {
  // Home
  "CHAIR", "TABLE", "SHELF", "CLOSET", "CANDLE", "CARPET", "FRAME", "TRUNK", "CRATE", "BUCKET",
  "SPONGE", "TOWEL", "DUSTER", "BASKET", "KNIFE", "PLATE", "SAUCER", "WHISK", "APRON", "GLOBE",
  "MAGNET", "TORCH", "PURSE", "WATCH", "BENCH", "PORCH", "BEACON",
  // Tools
  "SHOVEL", "WRENCH", "PLIERS", "CHISEL", "SCREW", "BOLTS", "NAILS", "HINGE", "CHAIN", "CABLE",
  "PLANK", "BRICK",
  // Food
  "BREAD", "BAGEL", "SCONE", "WAFER", "CRUST", "DONUT", "HONEY", "SYRUP", "SUGAR", "FLOUR", "CREAM",
  "YOGURT", "CANDY", "FUDGE", "CRUMB", "CHIPS", "PICKLE", "GRAVY", "SAUCE", "BROTH", "MOCHA",
  "JUICE", "CIDER",
  // Spices
  "NUTMEG", "CUMIN", "CLOVE", "SPICE", "HERBS", "BASIL", "THYME", "GARLIC",
  // Fruit and vegetables
  "PEACH", "MANGO", "LEMON", "MELON", "GRAPE", "ORANGE", "OLIVE", "PRUNE", "DATES", "RADISH",
  "TURNIP", "BEANS", "WHEAT", "GRAINS", "ALMOND", "PEANUT", "WALNUT", "CASHEW",
  // Clothes
  "SCARF", "GLOVE", "JACKET", "SHIRT", "BLOUSE", "TUNIC", "SKIRT", "JEANS", "CLOGS", "CLOAK",
  "POCKET", "BADGE", "LOCKET", "THREAD",
  // Study
  "PENCIL", "CRAYON", "BRUSH", "PAINT", "FOLDER", "BINDER", "STAPLE", "STAMP", "PARCEL", "POSTER",
  "DIARY", "ALBUM", "PRISM", "MEDAL", "TROPHY", "CROWN", "PEARL", "AMBER", "MARBLE",
  // Music
  "PIANO", "GUITAR", "FLUTE", "BANJO", "VIOLA", "DRUMS", "ORGAN", "BUGLE", "CHIME", "CYMBAL",
  // Play
  "CARDS", "BLOCKS", "DARTS", "SWING", "SLIDE", "WAGON", "RACKET", "HOCKEY",
  // Transport
  "TRAIN", "TRUCK", "CAMPER", "SUBWAY", "CANOE", "YACHT", "BARGE", "ANCHOR", "PEDAL", "ROCKET",
  "PLANE", "GLIDER", "SLEIGH",
  // Places
  "CASTLE", "TOWER", "BRIDGE", "CABIN", "CHALET", "HOTEL", "MOTEL", "LODGE", "STABLE", "CHAPEL",
  "GARDEN", "MARKET", "BAKERY",
  // Nature
  "OCEAN", "STREAM", "WAVES", "DELTA", "ISLAND", "BEACH", "DUNES", "ROCKS", "STONE", "CORAL",
  "CLOUD", "FROST", "MEADOW", "FIELD", "GROVE", "FOREST", "JUNGLE", "PLANET", "COMET",
  // Plants
  "MAPLE", "BIRCH", "CEDAR", "ASPEN", "SPRUCE", "ACORN", "BRANCH", "PETAL", "TULIP", "DAISY",
  "PANSY", "PEONY", "ORCHID", "VIOLET", "LOTUS", "CLOVER",
  // Animals
  "ZEBRA", "TIGER", "HORSE", "CAMEL", "BISON", "RHINO", "SLOTH", "BADGER", "MOUSE", "DONKEY",
  "MONKEY", "LEMUR", "LIZARD", "GECKO", "SNAIL",
  // Sea
  "SALMON", "WHALE", "WALRUS", "OYSTER", "SHRIMP",
  // Birds
  "ROBIN", "FINCH", "RAVEN", "STORK", "HERON", "CRANE", "FALCON", "PIGEON", "TOUCAN", "TURKEY",
  // Jobs
  "BAKER", "MINER", "NURSE", "PILOT", "SAILOR", "TAILOR", "BUTLER", "KNIGHT", "WIZARD", "PIRATE",
};

const WordList WORDS_EN = {WORDS, sizeof(WORDS) / sizeof(WORDS[0])};
