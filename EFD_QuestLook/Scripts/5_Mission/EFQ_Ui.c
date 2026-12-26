const int EFQ_BG2      = 0xFF080908;
const int EFQ_PANEL    = 0xFF151613;
const int EFQ_PANEL2   = 0xFF1C1D1A;
const int EFQ_LINE     = 0xFF2B2C27;
const int EFQ_LINE2    = 0xFF3B3C35;
const int EFQ_TEXT     = 0xFFD2CBB8;
const int EFQ_TEXT2    = 0xFFB7B09D;
const int EFQ_DIM      = 0xFF968E7D;
const int EFQ_OFF      = 0xFF6F6A5E;
const int EFQ_WHITE    = 0xFFFFFFFF;
const int EFQ_GOLD     = 0xFFC9A862;
const int EFQ_GOLDHI   = 0xFFDCBF7C;
const int EFQ_GOLD2    = 0xFFEFE5C9;
const int EFQ_GOLDBG   = 0xFF2A2415;
const int EFQ_GOLDBG2  = 0xFF3A3119;
const int EFQ_GOLDLINE = 0xFF5A4A28;
const int EFQ_KHAKI    = 0xFF9A8866;
const int EFQ_RUST     = 0xFFC8452F;
const int EFQ_RUST2    = 0xFFEE9A88;
const int EFQ_RUSTBG   = 0xFF2A1411;
const int EFQ_STEEL    = 0xFF6F8FA5;
const int EFQ_STEEL2   = 0xFFA9C2D3;
const int EFQ_STEELBG  = 0xFF161C21;
const int EFQ_OLIVE    = 0xFF8AA36A;
const int EFQ_OLIVE2   = 0xFFC3D3AD;
const int EFQ_OLIVEBG  = 0xFF1A2018;
const int EFQ_OLIVELN  = 0xFF3F4D33;
const int EFQ_DARK     = 0xFF0D0E0C;

const int EFQ_REST = 0;
const int EFQ_GO   = 1;
const int EFQ_GREY = 2;
const int EFQ_LIT  = 3;
const int EFQ_CHIP = 4;

const int EFQ_F_BODY = 0;
const int EFQ_F_HEAD = 1;
const int EFQ_F_BOLD = 2;
const string EFQ_W_BODY = "GFJPOTPFHHNNFIFIOPOPOOOOPPFFNNNLVOPPQONRQFIPLVQTOTPPNQOWONNGIGNNHMOLOMIOOFFMFVONOOJMIOLSLLMHFHN";
const string EFQ_W_HEAD = "GFGRMQOCFFIKDKDLOIMMMMNLNNDDHKHMUNONOMMOOIMNLTPOOOOMLONVMMLELEKKEMMLMMILMEELETMMMMKKJMLQKLKHEHO";
const string EFQ_W_BOLD = "HFIRNSNDGGJLELEMOIMMNNOLOOEEILIMVNOOOMMOOJMNMTPPOPONMONVNNMFMFLKFNNMNMJMNFFLFTNMNNLLKNMRLMKHFHO";

const float EFQ_TILE = 238;

const float EFQ_LINEH = 1.25;

const int EFQ_ABOVE = 500;
const int EFQ_ABOVE_ITEM = 201;

class EFQ_Tile
{
	string CaptionText;
	string ValueText;
	string TitleText;
	string IconName;
	string ItemClass;
	string TraderId;
	int ValueInk;
}

class EFQ_Ui
{
	static bool s_NewPanel;

	static bool s_Broken;

	static float Px(float at1080)
	{
		return at1080 * TextScale();
	}

	static void Stage(Widget w)
	{
		if (!w)
			return;
		float wide = 1920 * TextScale() / EFTK_UiFmt.ScreenW();
		float tall = 1080 * TextScale() / EFTK_UiFmt.ScreenH();
		w.SetPos((1 - wide) / 2, (1 - tall) / 2);
		w.SetSize(wide, tall);
	}

	static void Spread(Widget root, string name)
	{
		Widget w = root.FindAnyWidget(name);
		if (!w)
			return;
		float wide = EFTK_UiFmt.ScreenW() / (1920 * TextScale());
		float tall = EFTK_UiFmt.ScreenH() / (1080 * TextScale());
		w.SetPos((1 - wide) / 2, (1 - tall) / 2);
		w.SetSize(wide, tall);
	}

	static void SpreadStrip(Widget root, string name, float top, float high)
	{
		Widget w = root.FindAnyWidget(name);
		if (!w)
			return;
		float wide = EFTK_UiFmt.ScreenW() / (1920 * TextScale());
		w.SetPos((1 - wide) / 2, top);
		w.SetSize(wide, high);
	}

	static float TextScale()
	{
		float w = EFTK_UiFmt.ScreenW();
		float h = EFTK_UiFmt.ScreenH();
		return Math.Min(w / 1920.0, h / 1080.0);
	}

	static Widget Make(string piece, Widget parent)
	{
		WorkspaceWidget ws = GetGame().GetWorkspace();
		Widget made = null;
		switch (piece)
		{
			case "menu": made = ws.CreateWidgets("EFD_QuestLook/GUI/layouts/efq_menu.layout", parent); break;
			case "panel": made = ws.CreateWidgets("EFD_QuestLook/GUI/layouts/efq_panel.layout", parent); break;
			case "trader": made = ws.CreateWidgets("EFD_QuestLook/GUI/layouts/efq_trader.layout", parent); break;
			case "group": made = ws.CreateWidgets("EFD_QuestLook/GUI/layouts/efq_group.layout", parent); break;
			case "row": made = ws.CreateWidgets("EFD_QuestLook/GUI/layouts/efq_row.layout", parent); break;
			case "section": made = ws.CreateWidgets("EFD_QuestLook/GUI/layouts/efq_section.layout", parent); break;
			case "objective": made = ws.CreateWidgets("EFD_QuestLook/GUI/layouts/efq_objective.layout", parent); break;
			case "item": made = ws.CreateWidgets("EFD_QuestLook/GUI/layouts/efq_item.layout", parent); break;
			case "more": made = ws.CreateWidgets("EFD_QuestLook/GUI/layouts/efq_more.layout", parent); break;
			case "tray": made = ws.CreateWidgets("EFD_QuestLook/GUI/layouts/efq_tray.layout", parent); break;
			case "ghost": made = ws.CreateWidgets("EFD_QuestLook/GUI/layouts/efq_ghost.layout", parent); break;
			case "reward": made = ws.CreateWidgets("EFD_QuestLook/GUI/layouts/efq_reward.layout", parent); break;
			case "text": made = ws.CreateWidgets("EFD_QuestLook/GUI/layouts/efq_text.layout", parent); break;
			case "pill": made = ws.CreateWidgets("EFD_QuestLook/GUI/layouts/efq_pill.layout", parent); break;
			case "confirm": made = ws.CreateWidgets("EFD_QuestLook/GUI/layouts/efq_confirm.layout", parent); break;
			case "confirm2": made = ws.CreateWidgets("EFD_QuestLook/GUI/layouts/efq_confirm2.layout", parent); break;
			case "hand": made = ws.CreateWidgets("EFD_QuestLook/GUI/layouts/efq_hand.layout", parent); break;
			case "take": made = ws.CreateWidgets("EFD_QuestLook/GUI/layouts/efq_take.layout", parent); break;
			case "carried": made = ws.CreateWidgets("EFD_QuestLook/GUI/layouts/efq_carried.layout", parent); break;
			case "sort": made = ws.CreateWidgets("EFD_QuestLook/GUI/layouts/efq_sort.layout", parent); break;
			case "picture": made = ws.CreateWidgets("EFD_QuestLook/GUI/layouts/efq_picture.layout", parent); break;
			case "complete1": made = ws.CreateWidgets("EFD_QuestLook/GUI/layouts/efq_complete1.layout", parent); break;
			case "complete2": made = ws.CreateWidgets("EFD_QuestLook/GUI/layouts/efq_complete2.layout", parent); break;
			case "complete4": made = ws.CreateWidgets("EFD_QuestLook/GUI/layouts/efq_complete4.layout", parent); break;
			case "loading": made = ws.CreateWidgets("EFD_QuestLook/GUI/layouts/efq_loading.layout", parent); break;
		}
		if (made)
			Fit(made, TextScale());
		else
			Print("[EFD_QuestLook] layout did not load: " + piece);
		return made;
	}

	static Widget Whole(string piece, TStringArray needed, Widget parent = null)
	{
		for (int i = 0; i < 4; i++)
		{
			Widget made = Make(piece, parent);
			if (made && HasAll(made, needed))
				return made;
			if (made)
				made.Unlink();
		}
		return null;
	}

	protected static bool HasAll(Widget root, TStringArray needed)
	{
		foreach (string name : needed)
		{
			if (!root.FindAnyWidget(name))
				return false;
		}
		return true;
	}

	static void Fit(Widget w, float k)
	{
		int id = w.GetUserID();
		TextWidget t = TextWidget.Cast(w);
		if (t && id >= 8)
			SetSizeOf(t, id, k);
		else if (!t && id > 100)
			FitLine(w, id, k);
		Widget child = w.GetChildren();
		while (child)
		{
			Fit(child, k);
			child = child.GetSibling();
		}
	}

	protected static void FitLine(Widget w, int id, float k)
	{
		float wide;
		float high;
		w.GetSize(wide, high);
		if (id < 200)
			high = LinePx(id - 100, k);
		else
			wide = LinePx(id - 200, k);
		w.SetSize(wide, high);
	}

	static int LinePx(float thick, float k)
	{
		int px = Math.Round(thick * k);
		if (px < 1)
			px = 1;
		return px;
	}

	static void SetSizeOf(TextWidget t, float size, float k)
	{
		t.SetTextExactSize(SizePx(size, k));
	}

	static int SizePx(float size, float k)
	{
		int scaled = Math.Round(size * k);
		if (scaled < 9)
			scaled = 9;
		return scaled;
	}

	static float LinesPx(int lines, float size)
	{
		float each = EFQ_LINEH * SizePx(size, TextScale());
		return each * lines;
	}

	static float FitSize(string text, float size, float maxW, float maxH, int font)
	{
		float res = size;
		while (res > 12 && Lines(text, res, maxW, font) * res * EFQ_LINEH + res / 2 > maxH)
			res = res - 1;
		return res;
	}

	protected static string Widths(int font)
	{
		if (font == EFQ_F_BODY)
			return EFQ_W_BODY;
		if (font == EFQ_F_BOLD)
			return EFQ_W_BOLD;
		return EFQ_W_HEAD;
	}

	static float TextW(string text, float size, int font)
	{
		string widths = Widths(font);
		int sum = 0;
		int n = text.Length();
		for (int i = 0; i < n; i++)
		{
			string letter = text.Get(i);
			int code = letter.ToAscii();
			if (code < 0)
				code = code + 256;
			if (code >= 128 && code < 192)
				continue;
			if (code < 32 || code > 126)
			{
				sum = sum + 14;
				continue;
			}
			string width = widths.Get(code - 32);
			sum = sum + width.ToAscii() - 64;
		}
		float k = TextScale();
		return (sum * SizePx(size, k) / 24.0) / k;
	}

	static int Lines(string text, float size, float maxW, int font)
	{
		string all = text;
		all.Replace("\n\n", "\n \n");
		TStringArray paras = new TStringArray();
		all.Split("\n", paras);
		float space = TextW(" ", size, font);
		int lines = 0;
		foreach (string para : paras)
		{
			lines++;
			float at = 0;
			TStringArray words = new TStringArray();
			para.Split(" ", words);
			foreach (string word : words)
			{
				float w = TextW(word, size, font);
				if (at <= 0)
				{
					at = w;
				}
				else if (at + space + w > maxW)
				{
					lines++;
					at = w;
				}
				else
				{
					at = at + space + w;
				}
			}
		}
		if (lines < 1)
			lines = 1;
		return lines;
	}

	static string Cut(string text, float size, float maxW, int font)
	{
		if (TextW(text, size, font) <= maxW)
			return text;
		float room = maxW - TextW("...", size, font);
		int n = text.LengthUtf8();
		int keep = 0;
		float at = 0;
		for (int i = 0; i < n; i++)
		{
			at = at + TextW(text.SubstringUtf8(i, 1), size, font);
			if (at > room)
				break;
			keep = i + 1;
		}
		string res = text.SubstringUtf8(0, keep);
		return res.Trim() + "...";
	}

	static string CutLines(string text, float size, float maxW, int font, int most)
	{
		int lines = Lines(text, size, maxW, font);
		if (lines <= most)
			return text;
		int all = text.LengthUtf8();
		int n = all * (most + 1) / lines;
		if (n > all)
			n = all;
		string res = text;
		while (n > 6)
		{
			n = n - 3;
			res = text.SubstringUtf8(0, n);
			res = res.Trim() + "...";
			if (Lines(res, size, maxW, font) <= most)
				break;
		}
		return res;
	}

	static vector Here()
	{
		Man me = GetGame().GetPlayer();
		if (!me)
			return vector.Zero;
		return me.GetPosition();
	}

	static string Low(string text)
	{
		string res = text;
		res.ToLower();
		return res;
	}

	static int CompareText(string a, string b)
	{
		string left = Low(a);
		string right = Low(b);
		int res = 1;
		if (left < right)
			res = -1;
		else if (left == right)
			res = 0;
		return res;
	}

	static string Num(int n)
	{
		if (n < 10000)
			return n.ToString();
		string unit = "k";
		int tenths = n / 100;
		if (n >= 1000000)
		{
			unit = "M";
			tenths = n / 100000;
		}
		int whole = tenths / 10;
		int rest = tenths - whole * 10;
		if (rest == 0 || whole >= 100)
			return whole.ToString() + unit;
		return whole.ToString() + "." + rest.ToString() + unit;
	}

	static void Say(Widget root, string name, string value)
	{
		TextWidget t = TextWidget.Cast(root.FindAnyWidget(name));
		if (t)
			t.SetText(value);
	}

	static void Tint(Widget root, string name, int color)
	{
		Widget w = root.FindAnyWidget(name);
		if (w)
			w.SetColor(color);
	}

	static void Vis(Widget root, string name, bool show)
	{
		Widget w = root.FindAnyWidget(name);
		if (w)
			w.Show(show);
	}

	static void Edge(Widget root, string name, int color)
	{
		Widget w = root.FindAnyWidget(name);
		if (!w)
			return;
		Widget line = w.GetChildren();
		while (line)
		{
			line.SetColor(color);
			line = line.GetSibling();
		}
	}

	static string NameOf(string className)
	{
		string name = EFTK_UiFmt.ItemName(className);
		if (name == "")
			return className;
		return name;
	}

	static void Pic(Widget root, string name, string iconName, int color)
	{
		ImageWidget img = ImageWidget.Cast(root.FindAnyWidget(name));
		if (!img)
			return;
		EFTK_UiFmt.SetIconImage(img, iconName);
		img.SetColor(color);
		img.Show(true);
	}

	static bool Has(string text, string words)
	{
		string a = text;
		string b = words;
		a.ToLower();
		b.ToLower();
		return a.IndexOf(b) >= 0;
	}

	static void Turn(Widget root, string name, bool backwards)
	{
		ImageWidget caret = ImageWidget.Cast(root.FindAnyWidget(name));
		if (!caret)
			return;
		if (backwards)
			caret.SetRotation(0, 0, 0);
		else
			caret.SetRotation(0, 0, 180);
	}

	static bool Item(Widget root, string name, string className, EFTK_PreviewCache previews, bool window = false)
	{
		ItemPreviewWidget view = ItemPreviewWidget.Cast(root.FindAnyWidget(name));
		if (!view || !previews || className == "")
			return false;
		EntityAI thing = previews.Get(className);
		if (!thing)
			return false;
		if (window)
			view.SetSort(EFQ_ABOVE_ITEM);
		view.SetItem(thing);
		view.Show(true);
		return true;
	}

	static void ItemOrIcon(Widget root, string name, string iconName, string className, EFTK_PreviewCache previews, bool window = false)
	{
		if (!Item(root, name, className, previews, window))
			Pic(root, iconName, "item", EFQ_KHAKI);
	}

	static void Span(Widget w, out float top, out float bottom)
	{
		float x;
		float y;
		float wide;
		float high;
		w.GetScreenPos(x, y);
		w.GetScreenSize(wide, high);
		top = y;
		bottom = y + high;
	}

	static void TrimLine(Widget head, Widget view)
	{
		if (!head || !view)
			return;
		Widget line = head.FindAnyWidget("SecLine");
		if (!line)
			return;
		float top;
		float bottom;
		Span(view, top, bottom);
		float over;
		float under;
		Span(head, over, under);
		float at = over + (under - over) * 50 / 52;
		bool seen = at > top && at < bottom;
		if (line.IsVisible() != seen)
			line.Show(seen);
	}

	static void Place(Widget root, string name, float left, float top, float wide, float high, float tall)
	{
		Widget w = root.FindAnyWidget(name);
		if (!w)
			return;
		w.SetPos(left / EFQ_TILE, top / tall);
		w.SetSize(wide / EFQ_TILE, high / tall);
	}

	static void Bar(Widget root, string name, float part)
	{
		Widget w = root.FindAnyWidget(name);
		if (w)
			w.SetSize(Math.Clamp(part, 0, 1), 1);
	}

	static string Fill(string key, string a, string b = "", string c = "")
	{
		return EFTK_UiFmt.Fill(EFTK_UiFmt.Tr(key), a, b, c);
	}

	static void Heading(Widget root, string words, string number, int ink, float wide)
	{
		string name = Cut(words, 13, wide - 120, EFQ_F_BOLD);
		Say(root, "GrName", name);
		Tint(root, "GrName", ink);
		Say(root, "GrCount", number);
		float at = TextW(name, 13, EFQ_F_BOLD) + 12;
		Widget count = root.FindAnyWidget("GrCount");
		if (count)
			count.SetPos(at / wide, 16.0 / 42);
		if (number != "")
			at = at + TextW(number, 13, EFQ_F_HEAD) + 14;
		Widget rule = root.FindAnyWidget("GrLine");
		if (!rule)
			return;
		rule.SetPos(at / wide, 25.0 / 42);
		rule.SetSize(1 - at / wide, LinePx(1, TextScale()));
	}

	static void Middle(Widget button, string word, float size, float wide, float tall)
	{
		if (!button)
			return;
		Widget icon = button.FindAnyWidget(button.GetName() + "Icon");
		Widget label = button.FindAnyWidget(button.GetName() + "Label");
		if (!icon || !label)
			return;
		float left = (wide - 24 - TextW(word, size, EFQ_F_BOLD)) / 2;
		if (left < 8)
			left = 8;
		icon.SetPos(left / wide, (tall - 18) / 2 / tall);
		label.SetPos((left + 24) / wide, 0);
	}

	static void Paint(Widget button, int state)
	{
		if (!button)
			return;
		button.SetUserID(state);
		DrawButton(button, state, false);
	}

	static void Box(Widget box, int state)
	{
		if (!box)
			return;
		box.SetUserID(state);
		Hover(box, false);
	}

	protected static void DrawTab(Widget tab, int state, bool over)
	{
		string name = tab.GetName();
		bool on = state == EFQ_LIT;
		int ink = EFQ_DIM;
		if (on || over)
			ink = EFQ_GOLD2;
		int small = EFQ_OFF;
		if (on)
			small = EFQ_GOLD;
		Tint(tab, name + "Label", ink);
		Tint(tab, name + "Icon", ink);
		Tint(tab, name + "Count", small);
		Vis(tab, name + "Line", on);
	}

	protected static bool IsTab(Widget w)
	{
		string name = w.GetName();
		return name.IndexOf("BtnTab") == 0;
	}

	protected static void DrawButton(Widget button, int state, bool over)
	{
		if (IsTab(button))
		{
			DrawTab(button, state, over);
			return;
		}
		int fill = EFQ_PANEL2;
		int line = EFQ_LINE2;
		int ink = EFQ_TEXT;
		if (state == EFQ_CHIP)
		{
			fill = EFQ_PANEL;
			line = EFQ_LINE;
			ink = EFQ_DIM;
		}
		if (over)
		{
			line = EFQ_GOLD;
			ink = EFQ_GOLD2;
		}
		if (state == EFQ_GO)
		{
			fill = EFQ_GOLD;
			if (over)
				fill = EFQ_GOLDHI;
			line = fill;
			ink = EFQ_DARK;
		}
		else if (state == EFQ_GREY)
		{
			fill = EFQ_PANEL;
			line = EFQ_LINE;
			ink = EFQ_OFF;
		}
		else if (state == EFQ_LIT)
		{
			fill = EFQ_GOLDBG;
			if (over)
				fill = EFQ_GOLDBG2;
			line = EFQ_GOLD;
			ink = EFQ_GOLD2;
		}
		string name = button.GetName();
		Tint(button, name + "Bg", fill);
		Edge(button, name + "Edge", line);
		Tint(button, name + "Label", ink);
		Tint(button, name + "Icon", ink);
		Tint(button, name + "Key", ink);
	}

	static void Hover(Widget w, bool over)
	{
		if (!w || !ButtonWidget.Cast(w))
			return;
		string name = w.GetName();
		if (name == "EfqRow")
		{
			if (over)
				Tint(w, "RowBg", EFQ_PANEL2);
			else
				Tint(w, "RowBg", EFQ_PANEL);
			return;
		}
		if (name == "RowPinBtn")
		{
			int pin = EFQ_LINE2;
			if (over)
				pin = EFQ_GOLD2;
			else if (w.GetUserID() == 1)
				pin = EFQ_GOLD;
			Tint(w, "RowPin", pin);
			Widget row = w.GetParent();
			if (row && row.GetName() == "EfqRow")
				Hover(row, over);
			return;
		}
		if (name.IndexOf("SortBy") == 0)
		{
			Vis(w, name + "Hover", over);
			return;
		}
		if (name == "EfqTrader")
		{
			Vis(w, "TrHover", over);
			return;
		}
		if (name == "EfqCarried")
		{
			Vis(w, "CaHover", over);
			return;
		}
		if (name == "TkRow")
		{
			Vis(w, "TkHover", over);
			return;
		}
		if (name == "TkBox" || name == "HdAll")
		{
			int line = EFQ_LINE2;
			if (w.GetUserID() == 1 || (over && w.GetUserID() == 0))
				line = EFQ_GOLD;
			Edge(w, name + "Edge", line);
			return;
		}
		if (IsTab(w) || (w.FindAnyWidget(name + "Bg") && w.FindAnyWidget(name + "Edge")))
			DrawButton(w, w.GetUserID(), over);
	}

	protected static EFQ_Tile Describe(EFTK_ViewReward r, string trader, int amount, bool got)
	{
		EFQ_Tile t = new EFQ_Tile();
		t.IconName = "item";
		t.ValueInk = EFQ_GOLD2;
		string kind = Low(r.RewardKind);
		switch (kind)
		{
			case "money":
				t.IconName = EFTK_ClientStore.CurrencyIcon(r.ClassName);
				if (t.IconName == "")
					t.ItemClass = r.ClassName;
				t.ValueText = EFTK_UiFmt.Thousands(amount);
				t.CaptionText = EFTK_UiFmt.Upper(EFTK_UiFmt.ItemName(r.ClassName));
				break;
			case "progress":
				t.ValueText = EFTK_UiFmt.Thousands(amount);
				if (amount > 0)
					t.ValueText = "+" + t.ValueText;
				t.IconName = EFTK_Draw.ProgressIcon(r);
				t.CaptionText = EFTK_Draw.ProgressCaption(r);
				break;
			case "slot":
				t.ValueText = "+" + amount.ToString();
				t.CaptionText = EFTK_UiFmt.Upper(EFTK_UiFmt.Tr("#STR_EFTK_extra_slot"));
				t.IconName = "slot";
				break;
			case "standing":
				t.TraderId = trader;
				if (r.Trader != "")
					t.TraderId = r.Trader;
				t.IconName = "standing";
				t.ValueInk = EFQ_OLIVE2;
				t.ValueText = EFTK_UiFmt.SignedStanding(amount);
				t.CaptionText = EFTK_UiFmt.Upper(EFTK_UiFmt.TraderName(t.TraderId));
				break;
			case "unlock":
				DescribeUnlock(t, r, trader);
				break;
			case "draw":
				t.ValueText = r.Caption;
				t.CaptionText = EFTK_UiFmt.Tr("#STR_EFQ_maybe");
				break;
			default:
				t.ItemClass = r.ClassName;
				t.TitleText = ItemTitle(r);
				break;
		}
		if (amount < 0)
			t.ValueInk = EFQ_RUST2;
		if (r.ChancePct > 0 && r.ChancePct < 100 && !got)
			t.CaptionText = Fill("#STR_EFTK_chance", r.ChancePct.ToString());
		if (r.Unpaid)
			t.CaptionText = EFTK_UiFmt.Upper(EFTK_UiFmt.Tr("#STR_EFTK_not_active"));
		return t;
	}

	protected static string ItemTitle(EFTK_ViewReward r)
	{
		string title = NameOf(r.ClassName);
		string worn = EFTK_UiFmt.ConditionText(r.HealthPct);
		if (worn == "")
			return title;
		return title + " (" + worn + ")";
	}

	protected static void DescribeUnlock(EFQ_Tile t, EFTK_ViewReward r, string trader)
	{
		string what = EFTK_Text.PrefixOf(r.Unlock);
		string rest = EFTK_Text.AfterColon(r.Unlock);
		t.CaptionText = EFTK_Draw.UnlockCaption(r.Unlock);
		if (what == "trader")
		{
			t.TraderId = rest;
			t.IconName = "trader";
			t.ValueText = EFTK_UiFmt.TraderName(rest);
			return;
		}
		t.IconName = "unlock";
		t.ItemClass = EFTK_Draw.UnlockClass(r.Unlock, r.ClassName);
		t.TitleText = NameOf(t.ItemClass);
		if (r.UnlockLevel <= 0)
			return;
		string level = r.UnlockLevel.ToString();
		string seller = EFTK_Text.PrefixOf(rest);
		if (seller != "" && seller != trader)
			t.CaptionText = Fill("#STR_EFQ_unlock_who", EFTK_UiFmt.Upper(EFTK_UiFmt.TraderName(seller)), level);
		else if (what == "barter")
			t.CaptionText = Fill("#STR_EFQ_barter_at", level);
		else
			t.CaptionText = Fill("#STR_EFQ_unlock_at", level);
	}

	static EFTK_TileHandle Reward(Widget wrap, EFTK_ViewReward r, string trader, bool paid, EFTK_PreviewCache previews, bool window = false)
	{
		if (!wrap || !r)
			return null;
		Widget root = Make("reward", wrap);
		if (!root)
			return null;
		root.SetSize(Px(EFQ_TILE), Px(88));
		int amount = EFQ_Rewards.AmountOf(r, paid);
		bool got = paid && r.Applied != 0;
		EFQ_Tile t = Describe(r, trader, amount, got);

		bool drawn = false;
		if (t.ItemClass != "")
			drawn = Item(root, "RewPreview", t.ItemClass, previews, window);
		if (t.TraderId != "")
		{
			ImageWidget portrait = ImageWidget.Cast(root.FindAnyWidget("RewPortrait"));
			drawn = EFTK_UiFmt.SetPortrait(portrait, null, t.TraderId);
			if (portrait)
				portrait.Show(drawn);
		}
		if (t.IconName == "")
			t.IconName = "item";
		Pic(root, "RewIcon", t.IconName, EFQ_GOLD);
		Vis(root, "RewIcon", !drawn);
		Vis(root, "RewFir", r.Fir);
		Vis(root, "RewDim", r.Unpaid);
		bool locked = Low(r.RewardKind) == "unlock";
		bool counted = !locked && amount > 1 && t.TitleText != "";
		Vis(root, "RewLock", locked);
		Vis(root, "RewCount", counted);
		if (counted)
			Say(root, "RewCount", "x" + Num(amount));
		if (locked || counted)
			Place(root, "RewPreview", 10, 16, 56, 48, 88);

		if (t.TitleText == "")
		{
			Say(root, "RewCaption", Cut(t.CaptionText, 12, 156, EFQ_F_HEAD));
			Say(root, "RewValue", Cut(t.ValueText, 18, 154, EFQ_F_BOLD));
			Tint(root, "RewValue", t.ValueInk);
		}
		else
		{
			Say(root, "RewValue", "");
			SayTitle(root, t, r.Fir);
		}
		EFTK_TileHandle h = new EFTK_TileHandle();
		h.SelPanel = root.FindAnyWidget("RewSelBox");
		h.TileRoot = root;
		return h;
	}

	protected static void SayTitle(Widget root, EFQ_Tile t, bool marked)
	{
		float wide = 150;
		if (marked)
			wide = 136;
		int most = 3;
		float top = 12;
		float high = 76;
		if (t.CaptionText != "")
		{
			most = 2;
			top = 38;
			high = 46;
			Place(root, "RewCaption", 72, 20, 158, 18, 88);
		}
		Place(root, "RewName", 72, top, wide, high, 88);
		Say(root, "RewName", CutLines(t.TitleText, 15, wide - 4, EFQ_F_BOLD, most));
		Vis(root, "RewName", true);
		Say(root, "RewCaption", Cut(t.CaptionText, 12, 150, EFQ_F_HEAD));
		Vis(root, "RewCaption", t.CaptionText != "");
	}

	static Widget More(Widget wrap, int rest, float tall)
	{
		if (rest <= 0)
			return null;
		Widget root = Make("more", wrap);
		if (!root)
			return null;
		root.SetSize(Px(EFQ_TILE), Px(tall));
		Widget btn = root.FindAnyWidget("EfqMoreBtn");
		if (btn && tall > 80)
		{
			btn.SetPos(0, 12.0 / 88);
			btn.SetSize(230 / EFQ_TILE, 76.0 / 88);
		}
		Paint(btn, EFQ_REST);
		Say(root, "EfqMoreBtnLabel", Fill("#STR_EFQ_more", rest.ToString()));
		return root;
	}
}

modded class EFTK_WholeLayout
{
	override static Widget Make(string layout, TStringArray needed, Widget parent = null)
	{
		if (EFQ_Ui.s_NewPanel && layout == "eftk_panel.layout")
			return EFQ_Ui.Whole("panel", needed, parent);
		return super.Make(layout, needed, parent);
	}
}
