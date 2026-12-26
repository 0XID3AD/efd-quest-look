class EFQ_Rewards
{
	ref array<ref EFTK_ViewReward> Rows;
	protected ref TStringArray m_Keys;

	void EFQ_Rewards()
	{
		Rows = new array<ref EFTK_ViewReward>();
		m_Keys = new TStringArray();
	}

	static int AmountOf(EFTK_ViewReward r, bool paid)
	{
		if (paid && r.Applied != 0)
			return r.Applied;
		return r.Amount;
	}

	static bool IsMoney(EFTK_ViewReward r)
	{
		return EFQ_Ui.Low(r.RewardKind) == "money";
	}

	protected static int RankOf(string kind)
	{
		switch (kind)
		{
			case "money": return 0;
			case "progress": return 1;
			case "standing": return 2;
			case "slot": return 4;
			case "unlock": return 5;
			case "draw": return 6;
		}
		return 3;
	}

	void Add(EFTK_ViewReward r, string trader, bool paid)
	{
		if (!r)
			return;
		string kind = EFQ_Ui.Low(r.RewardKind);
		string who = r.Trader;
		if (who == "" && kind == "standing")
			who = trader;
		int amount = AmountOf(r, paid);
		string key = kind + "|" + EFQ_Ui.Low(r.ClassName) + "|" + r.ProgressKey + "|" + who + "|" + r.Unlock;
		key = key + "|" + r.UnlockLevel.ToString() + "|" + r.HealthPct.ToString() + "|" + r.Fir.ToString() + "|" + r.Unpaid.ToString();
		int chance = r.ChancePct;
		if (paid && r.Applied != 0)
			chance = 0;
		bool certain = chance <= 0 || chance >= 100;
		int at = -1;
		if (certain && kind != "draw")
			at = m_Keys.Find(key);
		if (at >= 0)
		{
			if (kind != "unlock")
				Rows[at].Amount = Rows[at].Amount + amount;
			return;
		}
		EFTK_ViewReward copy = new EFTK_ViewReward();
		copy.RewardKind = r.RewardKind;
		copy.ClassName = r.ClassName;
		copy.ProgressKey = r.ProgressKey;
		copy.Caption = r.Caption;
		copy.IconPath = r.IconPath;
		copy.Amount = amount;
		copy.Trader = who;
		copy.Unlock = r.Unlock;
		copy.UnlockLevel = r.UnlockLevel;
		copy.ChancePct = chance;
		copy.Fir = r.Fir;
		copy.HealthPct = r.HealthPct;
		copy.Unpaid = r.Unpaid;
		int rank = RankOf(kind);
		int place = Rows.Count();
		while (place > 0 && RankOf(EFQ_Ui.Low(Rows[place - 1].RewardKind)) > rank)
			place--;
		Rows.InsertAt(copy, place);
		m_Keys.InsertAt(key, place);
	}

	string Sign()
	{
		string sign = "";
		for (int i = 0; i < Rows.Count(); i++)
			sign += m_Keys[i] + "*" + Rows[i].Amount.ToString() + ";";
		return sign;
	}

	static void Promised(EFTK_ViewTask d, notnull array<ref EFTK_ViewReward> gets)
	{
		foreach (EFTK_ViewReward r : d.Rewards)
		{
			if (r && r.Choice == 0)
				gets.Insert(r);
		}
		if (d.RandomDraws > 0 && d.RandomRows.Count() > 0)
			gets.Insert(DrawTile(d, d.RandomDraws));
	}

	static void Choices(EFTK_ViewTask d, notnull array<ref EFTK_ViewReward> picks)
	{
		foreach (EFTK_ViewReward c : d.Choices)
		{
			if (c)
				picks.Insert(c);
		}
		foreach (EFTK_ViewReward r : d.Rewards)
		{
			if (r && r.Choice > 0)
				picks.Insert(r);
		}
	}

	static int ChoiceIndex(EFTK_ViewReward pick, int place)
	{
		if (pick.Choice > 0)
			return pick.Choice - 1;
		return place;
	}

	static void Paid(EFTK_ViewTask d, notnull array<ref EFTK_ViewReward> got)
	{
		foreach (EFTK_ViewReward r : d.Rewards)
		{
			if (r && r.Choice == 0)
				got.Insert(r);
		}
		array<ref EFTK_ViewReward> picks = new array<ref EFTK_ViewReward>();
		Choices(d, picks);
		foreach (EFTK_ViewReward picked : picks)
		{
			if (picked.Applied != 0)
				got.Insert(picked);
		}
		AddDrawn(d, got);
	}

	protected static EFTK_ViewReward DrawTile(EFTK_ViewTask d, int draws)
	{
		EFTK_ViewReward tile = new EFTK_ViewReward();
		tile.RewardKind = "draw";
		tile.Caption = EFQ_Ui.Fill("#STR_EFQ_maybe_got", draws.ToString(), d.RandomRows.Count().ToString());
		return tile;
	}

	protected static void AddDrawn(EFTK_ViewTask d, array<ref EFTK_ViewReward> got)
	{
		if (d.RandomDraws <= 0 || d.RandomRows.Count() == 0)
			return;
		TStringArray classes = new TStringArray();
		array<EFTK_ViewReward> marked = new array<EFTK_ViewReward>();
		foreach (EFTK_ViewReward row : d.RandomRows)
		{
			if (!row)
				continue;
			classes.Insert(EFQ_Ui.Low(row.ClassName));
			if (row.Applied != 0)
				marked.Insert(row);
		}
		int left = d.RandomDraws;
		foreach (EFTK_ViewReward paid : got)
		{
			string low = EFQ_Ui.Low(paid.ClassName);
			if (low != "" && classes.Find(low) >= 0)
				left--;
		}
		if (left == d.RandomDraws && marked.Count() <= left)
		{
			foreach (EFTK_ViewReward drawn : marked)
				got.Insert(drawn);
			left = left - marked.Count();
		}
		if (left > 0)
			got.Insert(DrawTile(d, left));
	}
}
