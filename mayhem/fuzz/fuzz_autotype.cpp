// Auto-Type sequences and entry placeholders. Both are stored in the database (an entry's
// Auto-Type sequence and window associations, and any field containing {USERNAME}, {T-CONV:...},
// {T-REPLACE-RX:...}, {REF:...}), so they come from whatever .kdbx the user opens.
// The input goes through AutoType::verifyAutoTypeSyntax (the check EditEntryWidget runs; it parses
// the sequence with AutoType::parseSequence) and Entry::resolveMultiplePlaceholders (what Auto-Type,
// the browser integration and the CLI call to expand fields). A fresh Database + Entry per input.
#include "fuzz_common.h"

#include "autotype/AutoType.h"
#include "core/Database.h"
#include "core/Entry.h"
#include "core/Group.h"

FUZZ_INIT_FUNCTION

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    const QString sequence =
        QString::fromUtf8(QByteArray(reinterpret_cast<const char*>(data), static_cast<qsizetype>(size)));

    Database db;
    auto* entry = new Entry();
    entry->setUuid(QUuid::createUuid());
    entry->setTitle(QStringLiteral("Title"));
    entry->setUsername(QStringLiteral("Username"));
    entry->setPassword(QStringLiteral("Password"));
    entry->setUrl(QStringLiteral("https://example.com/path?q=1"));
    entry->setNotes(QStringLiteral("notes"));
    entry->attributes()->set(QStringLiteral("attr"), QStringLiteral("decode%20me"));
    entry->setGroup(db.rootGroup());

    QString error;
    (void)AutoType::verifyAutoTypeSyntax(sequence, entry, error);
    (void)entry->resolveMultiplePlaceholders(sequence);
    return 0;
}
