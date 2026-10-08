# CMS market-data runtime

Branch `cms_kungfu` retains the existing local journal fixes through
`a99ac61b39ff26fd94febf86771eb0aa0b2d9b33` (nanotime, merge revalidation,
delayed next page) and the minimal Ubuntu/native build options.

`KUNGFU_JOURNAL_SHARED_READ=1` opts in to creating journal pages and the
preallocated `TEMP_PAGE` with mode 0644. Set umask 0022 in the market-data
supervisor. Existing files are not chmodded. With the variable absent (or not
exactly `1`), creation remains 0600. IPC/communication files remain 0600.
This is intended for public market data on a shared internal host; other local
users can read but cannot modify the journals. Do not enable it for private
trading journals.

CMS builds only journal/paged libraries without Wingchun or Python bindings.
The companion `yuealves/cms_market_gateway` repository supplies its minimal
`cms_paged` launcher, process supervision, build and packaging commands, and
both journal and UDP replay tests. Its launcher primes the lazy timer before
starting the page server, handles signals outside PageEngine's constructor,
and does not start trading controllers. Refer to that repository for the
deployable release and validation record.
