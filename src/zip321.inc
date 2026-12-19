static void drawQr(int x, int y, const Ticket *t) {
    int sz = qrcodegen_getSize(t->qr), a = 3;
    int p = x - sz * a / 2, q = y - sz * a / 2;
    box(p - 12, q - 12, sz * a + 24, sz * a + 24, WHITE, 255);
    for (int j = 0; j < sz; j++)
        for (int i = 0; i < sz; i++)
            if (qrcodegen_getModule(t->qr, i, j))
                box(p + i * a, q + j * a, a, a, 0x071114, 255);
}
static void solve(void) {
    box(0, 0, W, H, 0x030d11, 207);
    hud();
    txt(640, 115, 22, WHITE, 1,
        "Match a frame to a receipt using both shares and the last two digits of the code.");
    txt(640, 146, 16, DIM, 1,
        "The pickup code was in a public QR code. Compare the footage with the cash register.");
    for (int i = 0; i < 2; i++) {
        int x = 57 + i * 596, idx = g.index[i], cx = x + 285;
        Ticket *t = (i ? receipts : frames) + idx;
        Col c = pen[i];
        panel(x, 176, 570, 418, c);
        box(x + 1, 177, 568, 55, c, 22);
        txt(x + 23, 212, -23, c, 0,
            i ? "02     LUCA    /    CASH REGISTER" : "01     KLARA    /    QR INSPECTOR");
        txt(x + 545, 211, 17, WHITE, 2, "%d  /  3", idx + 1);
        if (!i) {
            drawQr(x + 133, 367, t);
            txt(x + 133, 493, 14, DIM, 1, "ZIP-321   /   TESTNET");
            txt(x + 260, 277, 16, DIM, 0, "FOOTAGE    /    FRAME  %d", t->id);
            txt(x + 260, 313, 17, WHITE, 0, "Memo field");
            txt(x + 260, 371, -53, c, 0, "CODE %04d", t->code);
            txt(x + 260, 429, 16, DIM, 0, "RECIPIENT SHARES");
            txt(x + 260, 479, -40, WHITE, 0, "%d / %d", t->ratio, 100 - t->ratio);
        } else {
            box(x + 24, 250, 521, 245, 0x102728, 255);
            for (int j = 0; j < 245; j += 5)
                box(x + 25, 250 + j, 519, 1, 0x0d181a, 120);
            txt(x + 46, 287, 19, c, 0, "RECEIPT  #%d", t->id);
            txt(x + 524, 286, 17, DIM, 2, "0.10 TAZ");
            for (int j = 0; j < 38; j++)
                box(x + 46 + j * 13, 304, 8, 1, DIM, 155);
            txt(x + 46, 349, 17, DIM, 0, "LAST DIGITS");
            txt(x + 292, 349, 17, DIM, 0, "SHARES");
            txt(x + 46, 411, -47, WHITE, 0, "**%02d", t->code);
            txt(x + 292, 411, -47, c, 0, "%d / %d", t->ratio, 100 - t->ratio);
            box(x + 47, 444, 477, 6, 0x647777, 255);
            box(x + 47, 444, 477 * t->ratio / 100, 6, c, 255);
            txt(x + 46, 479, 15, DIM, 0, "From the private pickup log");
        }
        int y = 536;
        box(x + 22, y - 16, 526, 1, c, 70);
        keycap(x + 23, y, i ? 107 : 65, i ? "<   /   >" : "A  /  D", c);
        txt(x + (i ? 147 : 101), y + 20, 16, WHITE, 0, "Browse");
        keycap(cx + 8, y, i ? 66 : 33, act[i], c);
        txt(cx + (i ? 85 : 52), y + 20, 16, g.locked[i] ? c : WHITE, 0,
            g.locked[i] ? "Undo" : "Confirm");
        if (g.locked[i]) {
            border(x + 3, 179, 564, 412, c, 255);
            tick(x + 535, 549, c);
        }
    }
    panel(222, 625, 836, 57, g.error > 0 ? RED : DIM);
    const char *state = g.error > 0   ? "No match. Check both shares and the last two digits."
                        : g.locked[0] ? "Klara picked a frame. Waiting for Luca's receipt."
                        : g.locked[1] ? "Luca picked a receipt. Waiting for Klara's frame."
                                      : "Pick one piece of evidence each and confirm both choices.";
    txt(640, 661, 20, g.error > 0 ? RED : WHITE, 1, "%s", state);
}
static void review(void) {
    const Ticket *a = &frames[g.index[0]], *r = &receipts[g.index[1]];
    const Ticket *current = g.redact ? &revised : a;
    bool ok = revisedOK(a, current);
    Col state = ok ? CYAN : SUN;
    int code = readMemo(current->uri);
    const char *field = strstr(current->uri, "&memo.1=");
    box(0, 0, W, H, 0x030d11, 216);
    hud();
    txt(640, 115, 23, WHITE, 1, "Anyone could read the code before payment.");
    txt(640, 146, 17, DIM, 1, "Fix the Zcash request. Keep both recipients and their shares. No payment will be sent.");
    panel(58, 176, 504, 418, SUN);
    panel(583, 176, 639, 418, CYAN);
    box(59, 177, 502, 54, SUN, 22);
    box(584, 177, 637, 54, CYAN, 22);
    txt(81, 212, -22, SUN, 0, "01    KLARA    /    REQUEST");
    txt(537, 210, 15, WHITE, 2, "FRAME  %d", a->id);
    txt(607, 212, -22, CYAN, 0, "02    LUCA    /    VERIFY");
    txt(1197, 210, 15, WHITE, 2, "RECEIPT  #%d", r->id);
    drawQr(310, 358, current);
    txt(310, 486, 15, DIM, 1, "ZIP 321    /    TESTNET    /    0.10 TAZ");
    box(81, 512, 458, 1, SUN, 77);
    keycap(82, 536, 36, "E", SUN);
    txt(135, 556, 18, WHITE, 0, g.redact ? "Restore original QR" : "Remove memo from QR");
    txt(610, 268, 15, DIM, 0, "RECIPIENTS");
    txt(1194, 268, 17, CYAN, 2, "Both addresses unchanged");
    txt(610, 309, 15, DIM, 0, "AMOUNTS");
    txt(1194, 309, 18, WHITE, 2, "0.0%d TAZ   /   0.0%d TAZ", a->ratio / 10, 10 - a->ratio / 10);
    box(610, 327, 584, 7, CYAN, 220);
    box(610, 327, 584 * a->ratio / 100, 7, SUN, 255);
    box(608, 355, 588, 140, state, 16);
    box(608, 355, 4, 140, state, 255);
    if (field) txt(632, 387, 17, state, 0, "%s", field + 1);
    else txt(632, 387, 17, state, 0, "memo.1 removed");
    if (code >= 0) {
        txt(632, 437, -36, WHITE, 0, "CODE %04d", code);
        txt(632, 473, 17, DIM, 0, "Anyone can decode Base64url without a key.");
    } else {
        txt(632, 437, -32, WHITE, 0, "No code in the link");
        txt(632, 473, 17, DIM, 0, "The new QR only contains addresses and amounts.");
    }
    box(608, 512, 589, 1, CYAN, 77);
    keycap(608, 536, 74, "ENTER", CYAN);
    txt(700, 556, 18, WHITE, 0, "Verify new request");
    panel(149, 625, 982, 57, g.error > 0 ? RED : state);
    const char *msg = g.error > 0 ? "Check failed. The code is still visible in the QR."
                    : ok ? "Compare the amounts. Luca, press Enter to confirm the fix."
                         : "Klara, press E. Luca, check what changed in the request.";
    txt(640, 661, 19, g.error > 0 ? RED : WHITE, 1, "%s", msg);
}
