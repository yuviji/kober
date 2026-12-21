"""An LLM agent miner: a model writes C from the target's listing, the pinned checker scores it, repeat.

This is a miner-side baseline, never run by validators. It reads only what a miner receives (`task.json`,
`target.o`, `context.h`), so it measures how far a general model plus the checker's own feedback loop gets on
issued tasks, and whether the tasks leave room above the floor `F`.
"""

from kober.agent.budget import BudgetExceeded, SpendLedger
from kober.agent.miner import AgentBudget, AgentMiner, AgentResult
from kober.agent.model import ChatModel, ModelReply, ScriptedModel, XaiModel

__all__ = ["AgentBudget", "BudgetExceeded", "SpendLedger", "AgentMiner", "AgentResult", "ChatModel", "ModelReply", "ScriptedModel", "XaiModel"]
