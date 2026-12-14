# Speaker for the music player

![Seller image showing a speaker and MAX98357A amplifier boards](images/max98357-product-listing.jpeg)

## What is confirmed

- I have one small rectangular speaker, visible in my equipment photo on 2026-12-12. It has red and black wires ending in a small white two-pin plug.
- The image above is the **seller's image**, not a photo of my exact speaker. My equipment photo showed a similar speaker but no readable rear label.
- The amplifier board is marked `4–8Ω 3W`; that is the **amplifier's speaker-load marking**, not a measured or printed rating for this speaker.

## What the sale page claims

- The sale page supplied by the user says the speaker impedance is **4 Ω**. The physical speaker has no printed Ω or W rating, so 4 Ω is a **seller claim**, not a measurement of this exact unit.
- The same paragraph mentions **5 V**, **10% THD**, **Class D**, **2.7–5.5 Vdc**, and thermal/current protection. Those describe the amplifier chip or an amplifier test condition; they do **not** establish a 5 V speaker rating or a speaker wattage.
- A 4 Ω speaker is within the received amplifier board's printed `4–8Ω` load range. The speaker's own power-handling limit remains unknown. The [chip datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/max98357a-max98357b.pdf) specifies a 2.5–5.5 V supply for the **amplifier**, and quotes output power into a 4 Ω load at 5 V; those are not speaker specifications.

## Before connecting it

- Treat the seller's 4 Ω claim as provisional. Confirm the speaker is a passive moving-coil type; a measurement or manufacturer datasheet would strengthen the impedance identification.
- Because its W rating is unknown, start any later sound test at low output level and do not assume the amplifier's printed `3W` is safe continuous power for this speaker.
- The white two-pin plug does not match the amplifier's screw terminal directly. Plan a suitable connection without cutting or modifying the lead until the speaker and terminal are identified.
- The amplifier's `OUT+` and `OUT−` are both driven outputs; neither speaker lead goes to ground. [Analog Devices MAX98357A/B datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/max98357a-max98357b.pdf)
