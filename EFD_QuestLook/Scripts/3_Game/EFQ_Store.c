const string EFQ_QUEST_ID = "\"Id\"";
const string EFQ_BLANKS   = " \n\t";

modded class EFTK_ClientStore
{
	protected static bool EFQ_IsListFor(EFTK_PartBuffer b, int routeId)
	{
		if (!b || !s_SerialRoute)
			return false;
		if (b.Channel != EFTK_CH_LIST)
			return false;
		int route = 0;
		s_SerialRoute.Find(b.Serial, route);
		return route == routeId;
	}

	static int EFQ_PiecesFor(int routeId)
	{
		int n = 0;
		if (!s_Parts || routeId <= 0)
			return n;
		foreach (string key, EFTK_PartBuffer b : s_Parts)
		{
			if (EFQ_IsListFor(b, routeId))
				n += b.Got;
		}
		return n;
	}

	static EFTK_ViewList EFQ_ListSoFar(int routeId)
	{
		if (!s_Parts || routeId <= 0)
			return null;
		EFTK_PartBuffer fullest = null;
		int most = 0;
		foreach (string key, EFTK_PartBuffer b : s_Parts)
		{
			if (!EFQ_IsListFor(b, routeId))
				continue;
			if (b.Got <= most)
				continue;
			most = b.Got;
			fullest = b;
		}
		if (!fullest)
			return null;
		string text = EFQ_TextSoFar(fullest);
		if (text == "")
			return null;
		EFTK_ViewList list = new EFTK_ViewList();
		string error;
		JsonSerializer js = new JsonSerializer();
		if (!js.ReadFromString(list, text, error))
			return null;
		list.Normalize();
		return list;
	}

	protected static int EFQ_QuestEnd(string piece)
	{
		int at = piece.LastIndexOf(EFQ_QUEST_ID);
		string before = "{,}";
		for (int i = 0; i < before.Length(); i++)
		{
			string want = before.Get(i);
			string got = "";
			while (at > 0)
			{
				at--;
				got = piece.Get(at);
				if (EFQ_BLANKS.IndexOf(got) < 0)
					break;
			}
			if (got != want)
				return -1;
		}
		return at;
	}

	protected static string EFQ_TextSoFar(EFTK_PartBuffer b)
	{
		int inRow = 0;
		foreach (int seen : b.Seen)
		{
			if (seen == 0)
				break;
			inRow++;
		}
		for (int i = inRow - 1; i >= 0; i--)
		{
			string piece = b.Parts[i];
			int at = EFQ_QuestEnd(piece);
			if (at < 0)
				continue;
			string text = "";
			for (int k = 0; k < i; k++)
				text += b.Parts[k];
			string end = piece.Substring(0, at + 1);
			return text + end + "]}";
		}
		return "";
	}
}
