# SkytechX – algoritmy transformácie a vykreslenia hviezdnej mapy

Tento dokument popisuje, ako SkytechX prevádza nebeské súradnice na pixely a ako kreslí hviezdy. Ku každému kroku uvádza miesto v kóde.

---

## 0. Prehľad celého reťazca

```
RA/Dec (J2000, katalóg)
   │  vlastný pohyb  (calculateProperMotion)           – §5
   ▼
RA/Dec (epocha mapy)
   │  sférické → kartézske  (trfRaDecToPointNoCorrect) – §1
   ▼
w = (x, y, z) na jednotkovej sfére
   │  frustum culling  (SKPLANECheckFrustumToPoint)    – §3
   │  M = Precesia · Orientácia · Posun · Zrkadlenie · Projekcia  – §2
   │  perspektívne delenie w  (SKVECTransform)
   ▼
NDC (−1…1)
   │  viewport  (trfProjectPoint)                      – §2.6
   ▼
pixel (sx, sy)  →  sprite hviezdy  (CStarRenderer)     – §6
```

Výber viditeľných oblastí oblohy (octree nad GSC regiónmi) je v §4. Inverzná transformácia (pixel → RA/Dec, napr. pre myš) je v §7.

**Konvencie v kóde**
- Uhly sú v radiánoch.
- Matice sú 4×4 v štýle DirectX: **riadkový vektor krát matica** (`v' = v · M`). Pri násobení `A * B` sa preto najprv aplikuje `A` a potom `B`.
- Súradnicový systém je ľavotočivý a kamera sa pozerá po osi **+z**.

---

## 1. Sférické → kartézske súradnice

`transform.cpp:373` – `trfRaDecToPointNoCorrect`

```
x = cos(−δ) · sin(−α)
y = sin(−δ)
z = cos(−δ) · cos(−α)
```

Výsledkom je jednotkový vektor na nebeskej sfére. Znamienka mínus otáčajú orientáciu tak, aby pri pohľade „zvnútra sféry“ rástla RA doľava (na východ) a deklinácia hore. Na obrazovke je totiž os y otočená nadol.

Varianta `trfRaDecToPointCorrectFromTo` (`transform.cpp:354`) najprv precesuje (α, δ) medzi dvomi epochami (pozri `precess()`), až potom prevedie na vektor.

---

## 2. Transformačná matica pohľadu

`transform.cpp:205` – `trfCreateMatrixView(ast, mapView, w, h)`. Volá sa raz na snímku zo `smRenderSkyMap` (`skymap.cpp:1548`).

### 2.1 „Spherify“ – úprava zorného poľa

Kamera nie je v strede sféry. Je posunutá dozadu o `spherify = 0.75` (polomer sféry je 1). Vďaka tomu pri veľkých zorných poliach (celá obloha) vzniká menšie skreslenie než pri čistej gnómonickej projekcii zo stredu. Projekcia je potom niečo medzi gnómonickou a stereografickou.

Treba preto prepočítať, aký uhol musí mať kamera, aby zachytila požadované zorné pole `fov` merané zo stredu sféry. Kosínusová veta v trojuholníku stred–kamera–okraj zorného poľa:

```
c  = spherify
an = π − fov/2
a  = sqrt(1 + c² − 2·c·cos(an))          // vzdialenosť kamera → okraj FOV na sfére
A  = acos((c² + a² − 1) / (2·c·a))        // uhol pri kamere
fovKamera = 2·A
```

Mierka pre prevod uhlov na pixely: `dxArcSec = šírka_px / fov_v_stupňoch`.

### 2.2 Projekčná matica

`core/skmatrix.cpp:132` – `SKMATRIXProjection(fovH, aspect, near, far)` (perspektíva, ľavotočivá, štýl D3D):

```
t = tan(fovH/2)
P = | 1/t      0           0          0 |
    | 0        aspect/t    0          0 |
    | 0        0           Q          1 |
    | 0        0          −Q·near     0 |      Q = far / (far − near)
```

Použité hodnoty: `near = NEAR_PLANE_DIST = 0.2`, `far = 2`, `aspect = šírka/výška`.

Zostavujú sa dve projekcie:
- `proj` s `fovKamera` – na vykresľovanie,
- `fproj` s `fovKamera · 1.2` – o 20 % širšia, iba na stavbu frusta (§3). Objekty pri okraji (veľké sprite, popisky, čiary) sa tak neodrežú predčasne.

### 2.3 Základné matice

`core/skmatrix.cpp`, riadkové vektory:

| funkcia | význam |
|---|---|
| `SKMATRIXRotateX(a)` | m22 = cos, m23 = sin, m32 = −sin, m33 = cos |
| `SKMATRIXRotateY(a)` | m11 = cos, m13 = −sin, m31 = sin, m33 = cos |
| `SKMATRIXRotateZ(a)` | m11 = cos, m12 = sin, m21 = −sin, m22 = cos |
| `SKMATRIXTranslate(x,y,z)` | m41..m43 = x, y, z |
| `SKMATRIXScale(x,y,z)` | diagonála |

### 2.4 Zloženie podľa typu súradníc

Spoločné časti:

```
Prec  = precessMatrix(J2000 → epocha mapy)          // §2.5
Mx    = RotateX(−mapView.y)        // stred mapy: deklinácia / výška
My    = RotateY( mapView.x)        // stred mapy: RA / azimut
Mz    = RotateZ( mapView.roll)     // otočenie obrazu
T     = Translate(0, 0, spherify)  // posun sféry pred kameru
S     = Scale(flipX ? −1 : 1, flipY ? −1 : 1, 1)
```

Epocha mapy je J2000, ak je zapnuté „epocha J2000“ v RA/Dec režime. Inak je to aktuálny JD.

| režim | `view` (svet → kamera) |
|---|---|
| **RA/Dec** (`SMCT_RA_DEC`) | `Prec · (My·Mx·Mz) · T` |
| **Alt/Az** (`SMCT_ALT_AZM`) | `Prec · (Gy·Gx) · (My·Mx·Mz) · T`, kde `Gx = RotateX(φ − 90°)`, `Gy = RotateY(LST + 180°)` |
| **Ekliptika** (`SMCT_ECL`) | `Prec · Gz · (My·Mx·Mz) · T`, kde `Gz = RotateZ(−ε)` (sklon ekliptiky) |

Výsledná matica na vykresľovanie:

```
m_matTransf = view · S · proj
```

V Alt/Az režime matice `Gx`, `Gy` otočia rovníkovú sféru do horizontálnej sústavy: najprv o miestny hviezdny čas okolo pólu, potom o (zemepisná šírka − 90°). Pozícia kamery `x, y` potom znamená azimut a výšku.

Uložia sa aj `m_matView = view`, `m_matProj = proj` a čistá rotácia `m_rot = (G…)·My·Mx·Mz·S`. Tú používa inverzná transformácia v §7.

### 2.5 Precesná matica

`precess.cpp:107` – `precessMatrix(jdFrom, jdTo)`, IAU 1976 (Lieske) precesné uhly:

```
T  = (jdFrom − J2000) / 36525        t = (jdTo − jdFrom) / 36525
ζ  = (2306.2181 + 1.39656·T − 0.000139·T²)·t + (0.30188 − 0.000345·T)·t² + 0.017998·t³   ["]
z  = ζ + (0.79280 + 0.000411·T)·t² + 0.000205·t³                                         ["]
θ  = (2004.3109 − 0.85330·T − 0.000217·T²)·t − (0.42665 + 0.000217·T)·t² − 0.041833·t³   ["]

Prec = RotateY(−z) · RotateX(θ) · RotateY(−ζ)
```

V tejto súradnicovej konvencii je pól osou y, preto sú rotácie okolo Y a X namiesto klasických Z a Y.

> Poznámka: cache v `precessMatrix` reálne nefunguje. `lastTo = lastTo;` sa nikdy neaktualizuje a `lastMat` sa neukladá. Matica sa preto počíta pri každom volaní (výsledok je správny, len sa nevyužije cache).

### 2.6 Projekcia bodu na obrazovku

`core/vecmath.cpp:104` – `SKVECTransform` (homogénne násobenie a delenie w):

```
(px, py, pz, pw) = (x, y, z, 1) · M
ndc = (px/pw, py/pw, pz/pw)
```

`transform.cpp:503` – `trfProjectPoint` (viewport):

```
sx = (int)(ndc.x · W/2 + W/2 + 0.5)
sy = (int)(ndc.y · H/2 + H/2 + 0.5)
```

Ďalšie varianty:
- `trfProjectPointNoCheck` – bez testu frusta,
- `trfProjectPointNoCheckDbl` – výsledok v `double`,
- `trfProjectLine` – úsečka s orezaním o frustum (`SKPLANECheckFrustumToLine(..., clip)`, `core/plane.cpp:111`).

---

## 3. Frustum (pyramída viditeľnosti) a culling

### 3.1 Stavba

Na konci `trfCreateMatrixView`, `transform.cpp` ~ř. 330:

1. `inv = (view · fproj)⁻¹`
2. Osem rohov NDC kocky (`x, y ∈ {−1, 1}`, `z ∈ {0, 1}`) sa transformuje cez `inv` späť do svetových súradníc.
3. Z trojíc rohov sa cez `SKPLANEFromPoint` (`core/plane.cpp:13`) zostaví **5 rovín**: ľavá, pravá, horná, dolná a blízka. Normála je `n = normalize((b−a) × (c−a))`, `dist = n·a`.

Zadná rovina sa nepoužíva, sféra je vždy „pred“ ňou.

### 3.2 Testy

`core/plane.cpp`:

| test | pravidlo |
|---|---|
| bod (`SKPLANECheckFrustumToPoint`) | viditeľný, ak pre všetkých 5 rovín `n·p − dist ≥ 0` |
| guľa (`...ToSphere`) | ako bod, ale toleruje vzdialenosť `−tan(r)` |
| polygón (`...ToPolygon`) | neviditeľný, ak pre **niektorú** rovinu ležia **všetky** vrcholy za ňou |
| úsečka (`...ToLine`) | ak sú oba konce za rovinou, je mimo. Ak je za rovinou len jeden, úsečka sa voliteľne oreže priesečníkom s rovinou |
| AABB (`BBox::checkFrustum`, `core/bbox.h:120`) | „p-vertex“ test: pre každú rovinu sa vezme roh boxu najviac v smere normály. Ak je aj ten za rovinou, box je neviditeľný |

---

## 4. Výber viditeľných oblastí oblohy (GSC regióny + octree)

`cgscreg.cpp`

Obloha je rozdelená na **9537 GSC regiónov** (`NUM_GSC_REGS`). Každý je obdĺžnik v RA/Dec (`RaMin…RaMax`, `DecMin…DecMax`) a má 4 rohy ako 3D vektory na sfére (`gscRegion_t.p[4]`). Hviezdy všetkých katalógov sú uložené po regiónoch.

### 4.1 Predpríprava (raz pri štarte)

`CGSCReg::loadRegions` (`cgscreg.cpp:212`):

1. Načíta `data/common/gscregions.dat` (rohy a rozsahy regiónov).
2. Pre každý región zostaví AABB z jeho 4 rohov.
3. `createOcTree()`: koreňový uzol je kocka `[−1.1, 1.1]³` okolo jednotkovej sféry. Rekurzívne sa delí na 8 oktantov do hĺbky `g_ocTreeDepth` (predvolene 4, teda 8⁴ = 4096 listov).
4. Do každého listu sa uložia indexy regiónov, ktorých AABB sa s listom pretína (`tRegList`).

### 4.2 Za behu (každý snímok)

`smRenderStars` (`skymap.cpp:716`):

```
visList = []
getVisibleRec(root):                         // cgscreg.cpp:135
    ak je uzol list: visList += uzol.tRegList
    inak pre každé dieťa: ak AABB(dieťa) ∩ frustum → getVisibleRec(dieťa)

pre región r vo visList:
    ak už bol r vykreslený → preskoč      (región môže byť vo viacerých listoch)
    ak polygón zo 4 rohov r je mimo frusta → preskoč   (presný test, §3.2)
    vykresli hviezdy regiónu zo všetkých katalógov
```

Poradie katalógov v regióne je od najhlbších po najjasnejšie: NOMAD → USNO-B1 → USNO-A2 → PPMXL → URAT1 → UCAC4 → UCAC5 → GSC → Tycho. Jasné hviezdy sa tak kreslia navrch.

---

## 5. Pozícia a jasnosť hviezdy

### 5.1 Vizuálna magnitúda (Tycho)

`tycho.h:84`. Magnitúdy sú uložené ako `short`: `mag = (m − 10000) / 1000`.

```
V ≈ VT − 0.09 · (BT − VT)
```

Je to štandardný prevod z Tycho fotometrie na Johnson V.

### 5.2 Hraničná magnitúda podľa zorného poľa

`cmapview.cpp:1341` – `getStarMagnitudeLevel`. V nastaveniach je tabuľka `starRange[i] = {fromFov, mag}`. Použije sa posledný riadok, pre ktorý platí `fov ≤ fromFov`. Ručný posun (klávesy +/−) sa pripočíta ako `starMagAdd`:

```
mapView.starMag = mag(fov) + starMagAdd
```

Rovnako funguje `getDsoMagnitudeLevel` pre DSO.

Slučka cez hviezdy regiónu končí (`break`) pri prvej hviezde slabšej ako `starMag`. Predpokladá sa teda, že hviezdy v regióne sú **zoradené podľa jasnosti**: Tycho už v dátovom súbore, hlboké katalógy (UCAC4/5, URAT1, NOMAD, USNO-B1) sa triedia `std::sort` pri načítaní regiónu.

### 5.3 Vlastný pohyb

`core/skutils.cpp:16` – `calculateProperMotion(rd, out, pmRa, pmDec, roky)`, kde `pmRa`, `pmDec` sú v mas/rok a `roky = rok(epocha mapy) − 2000`:

```
|μ|   = sqrt(cos²δ · pmRa² + pmDec²)          [mas/rok]
d     = |μ| · roky / 1000                      ["] → na radiány
smer  = atan2(pmRa, pmDec)                     (azimut pohybu od severu; pre zápornú dobu otočený)
out   = calcAngularDistance(α, δ, −smer, d)
```

`calcAngularDistance` (`core/skutils.cpp:8`) je „cieľový bod po veľkej kružnici“ zo vzdialenosti a azimutu:

```
δ' = asin( sinδ·cos d + cosδ·sin d·cos θ )
α' = α + atan2( sin θ·sin d·cosδ, cos d − sinδ·sinδ' )
```

> Pozor: Tycho-2 a väčšina moderných katalógov udáva `pmRA` už ako μα·cos δ. Ak to platí aj pre tunajšie dáta, `cos δ` vo výpočte |μ| je navyše a veľkosť pohybu pri vysokých deklináciách vychádza menšia. Smer (`atan2`) cos δ nepoužíva, takže je konzistentný s μα·cos δ. Overenie závisí od toho, ako konvertory katalógov ukladajú `pmRa`.

Voliteľne (`showProperMotion`) sa kreslí aj šípka vlastného pohybu: úsečka medzi aktuálnou polohou a polohou o `properMotionYearVec` rokov neskôr (`trfProjectLine`).

---

## 6. Vykreslenie hviezdy (sprite)

`cstarrenderer.cpp`

### 6.1 Atlas sprite-ov

`CStarRenderer::open` (`cstarrenderer.cpp:17`) načíta `data/stars/bitmaps/starsN.png` (štýl hviezd sa dá prepnúť).

- Obrázok je mriežka **8 stĺpcov × N riadkov**, bunka má rozmer `starSize × starSize`, kde `starSize = šírka / 8`. Šírka musí byť deliteľná 8 a výška `starSize`.
- **Stĺpec = spektrálna trieda** (farba): 0 = neutrálna, 1–7 = O/B … M.
- **Riadok = veľkostný stupeň** (index rastie so slabnúcou magnitúdou).
- Každá bunka sa oreže na skutočný obsah (bounding box nenulovej alfy s okrajom 1 px). Uloží sa do `pStarsOrig[spektrum][veľkosť]` a pracovná kópia do `pStars`.

**Sýtosť farieb** (`setConfig`, `cstarrenderer.cpp:188`): pri zmene nastavenia sa každý pixel prevedie do HSV a urobí sa `S' = clamp(S · sýtosť/100, 0, 255)`.

### 6.2 Spektrálna trieda z B−V

`CStarRenderer::getSPIndex` (`cstarrenderer.cpp:233`):

| B−V | index |
|---|---|
| ≥ 1.37 | 7 (M) |
| ≥ 0.81 | 6 (K) |
| ≥ 0.60 | 5 (G) |
| ≥ 0.32 | 4 (F) |
| ≥ −0.01 | 3 (A) |
| ≥ −0.30 | 2 (B) |
| inak | 1 (O) |

Pri Tycho hviezdach sa spektrálna trieda berie zo suplementu (`supp->spt`). Ak chýba, použije sa 0.

### 6.3 Veľkosť podľa magnitúdy

`getStarSize(mag)` (`cstarrenderer.cpp:106`), lineárne mapovanie:

```
brMag = starSizeFactor          (nastavenie, predvolene −0.5 = najjasnejšia „plná“ veľkosť)
faMag = maxMag = mapView.starMag
mag   = clamp(mag, brMag, faMag)
index = floor( N · (mag − brMag) / (faMag − brMag) ),   max N−1
```

Veľkosť sprite teda nezávisí od absolútnej magnitúdy, ale od jej **polohy medzi najjasnejšou a hraničnou magnitúdou**. Keď sa pri zoome zmení `starMag`, všetky hviezdy sa relatívne „prešklujú“.

### 6.4 Kreslenie

`renderStar` (`cstarrenderer.cpp:136`):

```
pix = pStars[spektrum][index]
drawPixmap(sx − w/2, sy − h/2, pix)
ak halo:
    op = (1 − clamp(index / (N/2), 0, 1)) · glowAlpha     // len jasnejšia polovica veľkostí
    ak op > 0.01:
        translate(sx, sy); rotate(mag · 20°); setOpacity(op)
        drawPixmap(−1.5w, −1.5w, 3w, 3h, halo)          // :/res/star_glow.png
return w/2   // polomer v px – používa sa na umiestnenie popisku a „klikací“ objekt
```

Rotácia halo o `mag · 20°` zabezpečuje, že lúče jasných hviezd nemajú všetky rovnakú orientáciu.

Po vykreslení sa hviezda zaregistruje ako map object (`addMapObj`, kvôli kliknutiu a tooltipu). Popisky (meno, Bayer, Flamsteed) idú do `g_labeling`. Ten ich na konci rozmiestni tak, aby sa neprekrývali.

---

## 7. Inverzná transformácia: pixel → RA/Dec

`transform.cpp:592` – `trfConvScrPtToXY(sx, sy)`. Používa sa pri myši, centrovaní a ťahaní mapy.

1. Lúč v priestore kamery:
   ```
   v = ( (2·sx/W − 1) / P11,  (2·sy/H − 1) / P22,  1 )
   ```
2. Priesečník lúča z bodu kamery `o = (0, 0, −spherify)` so sférou polomeru 1 (`intersect_sphere`, kvadratická rovnica):
   ```
   a = v·v,  b = 2·v·o,  c = o·o − 1,   t = (−b − √(b² − 4ac)) / 2a
   hit = o + t·v
   ```
   Lúč sa púšťa s opačným znamienkom (`−v`). Berie sa koreň `t ≤ 0`, teda priesečník na vzdialenej strane sféry, ktorý kamera vidí.
3. Spätná rotácia: `out = hit · m_rot⁻¹`.
4. Späť na sférické súradnice:
   ```
   α = atan2(out.z, out.x) − 90°    (normalizované do 0…360°)
   δ = −atan2(out.y, sqrt(out.x² + out.z²))
   ```
5. Ak je mapa v epoche J2000 v RA/Dec režime, výsledok sa precesuje J2000 → JD mapy.

---

## 8. Poradie vrstiev snímky

`skymap.cpp:1548` – `smRenderSkyMap`. Kreslí sa do `QImage pBmp` cez `CSkPainter`, potom sa celé skopíruje v `CMapView::paintEvent`.

1. `trfCreateMatrixView` – matice a frustum (§2, §3)
2. pozadie, Mliečna cesta, HiPS dlaždice, obrázky na pozadí
3. DSO, popisky DSO
4. súradnicové siete, čiary a hranice súhvezdí
5. **hviezdy** (§4–§6)
6. VO katalógy, mená súhvezdí, sledovanie objektov
7. asteroidy, kométy, planéty a mesiace, meteorické roje, satelity
8. popisky (`g_labeling.render`)
9. horizont, kresby, teleskop, legenda

V nočnom režime `paintEvent` prefarbí hotový obrázok: `pixel = (255 << 24) | (qGray(pixel) << 16)`, teda červený kanál = jas, zelený a modrý = 0.
