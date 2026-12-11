# Lullabet

A Pebble watchapp for the cognitive shuffle sleep technique. It shows one random word. Look at it,
close your eyes, and think of words starting with each of its letters in turn, picturing each one
for a few seconds.

Get it from the [Pebble app store](https://apps.repebble.com/115ecc66128744d78b65780f).

**Select** or **Down** shows another word. Words come from a shuffled deck, so none repeats until
the whole list has been shown.

## Settings

Words are Russian when the watch's language is Russian and English otherwise. To choose
explicitly, open the app's settings in the Pebble phone app (Apps → Lullabet → Settings); "Same as
watch" returns to the default. The settings page uses [Clay](https://www.npmjs.com/package/@rebble/clay)
(`src/pkjs/config.json`).

## Words

`src/c/words_ru.c` (234 words) and `src/c/words_en.c` (240) hold neutral, concrete nouns of 5–6
letters with no repeated letter. Letters few words start with are excluded: Ь, Ъ, Ы, Й, Ё, Щ in
Russian, X and Q in English. After editing a list, run:

```sh
python3 tools/check_words.py
```

## Build and install

```sh
pebble build                     # all platforms -> build/pebble-lullabet.pbw
pebble install --emulator flint  # try it in the emulator
pebble emu-app-config            # open the settings page for the emulator
pebble install --phone <ip>      # install via the phone's developer connection
```

Alternatively, open `build/pebble-lullabet.pbw` with the Pebble app on the phone.

The word is drawn in PT Sans Narrow Bold (`resources/fonts`, SIL OFL), limited to A–Z and А–Я, so
Cyrillic works without a language pack. The largest of 34–46 px (up to 60 px on emery and gabbro)
that fits the screen is used. After changing a font's `characterRegex`, run `pebble clean`: the
build does not regenerate fonts on its own.

## Store

`store/` holds the app store icons (80×80, 144×144) and a screenshot for every platform. Publish
with `pebble login`, then `pebble publish`.

## License

MIT for the code. PT Sans Narrow keeps its SIL OFL (`resources/fonts/OFL-PTSansNarrow.txt`).
